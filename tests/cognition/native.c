/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Application qualification only. Model and schedule come from a scratch checkout. */
#include <devices/timer.h>
#include <exec/memory.h>
#include <proto/agents.h>
#include <proto/exec.h>
#include <proto/inference.h>
#include <proto/timer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Library *AgentsBase, *InferenceBase;
struct Device *TimerBase;

#define REQUIRE(condition) do { if (!(condition)) { \
    printf("FAIL line %d: %s\n", __LINE__, #condition); goto cleanup; \
} } while (0)

enum { INPUTS = 30, OUTPUTS = 55, BATCHES = 6 };

static void *read_model(const char *path, ULONG *size)
{
    FILE *file = fopen(path, "rb");
    void *bytes = NULL;
    if (!file)
        return NULL;
    if (!fseek(file, 0, SEEK_END)) {
        long length = ftell(file);
        if (length > 0 && length <= 4 * 1024 * 1024 && !fseek(file, 0, SEEK_SET)) {
            bytes = malloc(length);
            if (bytes && fread(bytes, 1, length, file) == (size_t)length)
                *size = length;
            else {
                free(bytes);
                bytes = NULL;
            }
        }
    }
    fclose(file);
    return bytes;
}

static UQUAD ticks(ULONG *hz)
{
    struct EClockVal clock;
    *hz = ReadEClock(&clock);
    return (UQUAD)clock.ev_hi << 32 | clock.ev_lo;
}

static LONG async_advance(struct InfContext *context, struct InfSession *session,
                          const struct InfRequest *request, double *rates)
{
    struct InfRequestID id;
    LONG code = InfSubmitA(context, session, INF_ASYNC_ADVANCE, request, &id);
    if (code != INF_OK) {
        printf("async submit=%ld\n", (long)code);
        return code;
    }
    struct InfAsyncStatus done;
    while ((code = InfGetCompletion(context, &done)) == INF_EMPTY)
        Wait(InfCompletionSignal(context));
    if (code != INF_OK)
        return code;
    if (done.id.generation != id.generation || done.id.slot != id.slot)
        return INF_INVALID;
    code = done.status;
    if (code == INF_OK) {
        if (!(done.flags & INF_ASYNC_EFFECTS_COMMITTED))
            code = INF_EXECUTION_FAILED;
        else
            code = InfCopyResult(context, &id, rates, OUTPUTS * sizeof *rates);
    }
    if (code != INF_OK)
        printf("async terminal=%ld flags=%lu result=%ld bytes=%lu\n",
            (long)done.status, (unsigned long)done.flags, (long)code, (unsigned long)done.result_bytes);
    LONG acknowledged = InfAckCompletion(context, &id);
    LONG released = InfReleaseRequest(context, &id);
    if (acknowledged != INF_OK || released != INF_OK)
        printf("async ack=%ld release=%ld\n", (long)acknowledged, (long)released);
    return acknowledged == INF_OK && released == INF_OK ? code : INF_EXECUTION_FAILED;
}

static int seeded_snn(const void *bytes, ULONG length, const char *plan_path)
{
    struct InfModel *model = NULL;
    struct InfSession *session = NULL, *restored = NULL;
    struct InfContext *async = NULL;
    struct MsgPort *port = NULL;
    struct timerequest *timer = NULL;
    unsigned char *learned = NULL, *reloaded = NULL, *initial = NULL;
    const ULONG initial_signals = FindTask(NULL)->tc_SigAlloc;
    FILE *plan = fopen(plan_path, "r");
    int result = 20, timer_open = 0;
    double levels[INPUTS], rates[OUTPUTS], expected[BATCHES][OUTPUTS];
    struct InfTensor input = {.data = levels, .capacity = sizeof levels};
    struct InfTensor output = {.data = rates, .capacity = sizeof rates};
    struct InfSessionControl reset = {.size = sizeof reset, .operation = INF_CONTROL_RESET, .seed = 7};
    struct InfSessionControl saved = {.size = sizeof saved, .operation = INF_CONTROL_SAVE_LEARNING};
    ULONG free_before, free_model, free_session, hz = 0;
    UQUAD elapsed[2] = {0}, worst[2] = {0};
    unsigned total = 0;

    REQUIRE(plan);
    port = CreateMsgPort();
    REQUIRE(port);
    timer = (void *)CreateIORequest(port, sizeof *timer);
    REQUIRE(timer && !OpenDevice((CONST_STRPTR)TIMERNAME, UNIT_MICROHZ, &timer->tr_node, 0));
    timer_open = 1;
    TimerBase = timer->tr_node.io_Device;
    free_before = AvailMem(MEMF_ANY);
    REQUIRE(InfLoadModel(INF_BACKEND_SNN_CPU, INF_FORMAT_LIF_BINARY64, bytes, length, &model, NULL) == INF_OK);
    free_model = AvailMem(MEMF_ANY);
    REQUIRE(InfGetTensorInfo(model, INF_INPUT, &input.info) == INF_OK &&
        InfGetTensorInfo(model, INF_OUTPUT, &output.info) == INF_OK);
    REQUIRE(input.info.bytes == sizeof levels && output.info.bytes == sizeof rates);
    REQUIRE(InfCreateSession(model, &session, NULL) == INF_OK);
    free_session = AvailMem(MEMF_ANY);
    REQUIRE(InfSessionControlA(session, &reset) == INF_OK);
    REQUIRE(InfSessionControlA(session, &saved) == INF_OK && saved.used && saved.used < 65536);
    learned = malloc(saved.used);
    reloaded = malloc(saved.used);
    initial = malloc(saved.used);
    REQUIRE(learned && reloaded && initial);
    saved.capacity = saved.used;
    saved.bytes = initial;
    REQUIRE(InfSessionControlA(session, &saved) == INF_OK);
    for (unsigned repeat = 0; repeat < 2; ++repeat) {
        if (repeat)
            REQUIRE(InfCreateContext(&async) == INF_OK);
        rewind(plan);
        REQUIRE(InfSessionControlA(session, &reset) == INF_OK);
        for (unsigned batch = 0; batch < BATCHES; ++batch) {
            unsigned count;
            double reward;
            REQUIRE(fscanf(plan, "%u %lf", &count, &reward) == 2 && count && count <= 400);
            for (unsigned i = 0; i < INPUTS; ++i)
                REQUIRE(fscanf(plan, "%lf", &levels[i]) == 1);
            struct InfRequest request = {.size = sizeof request, .ticks = count,
                .flags = INF_REQUEST_REWARD, .input = &input, .output = repeat ? NULL : &output,
                .reward = reward, .learning_rate = .5};
            UQUAD start = ticks(&hz);
            LONG status = repeat ? async_advance(async, session, &request, rates) :
                InfRunRequestA(session, &request);
            UQUAD span = ticks(&hz) - start;
            REQUIRE(status == INF_OK);
            elapsed[repeat] += span;
            if (span > worst[repeat])
                worst[repeat] = span;
            total += count;
            if (!repeat) {
                memcpy(expected[batch], rates, sizeof rates);
                printf("RATES");
                for (unsigned i = 0; i < OUTPUTS; ++i)
                    printf(" %.17g", rates[i]);
                puts("");
            } else {
                REQUIRE(!memcmp(expected[batch], rates, sizeof rates));
            }
        }
    }
    REQUIRE(total == 4000 && InfCloseContext(async) == INF_OK);
    async = NULL;
    saved.bytes = learned;
    REQUIRE(InfSessionControlA(session, &saved) == INF_OK && memcmp(initial, learned, saved.used));
    REQUIRE(InfCreateSession(model, &restored, NULL) == INF_OK);
    struct InfSessionControl imported = saved;
    imported.operation = INF_CONTROL_LOAD_LEARNING;
    REQUIRE(InfSessionControlA(restored, &imported) == INF_OK);
    saved.bytes = reloaded;
    REQUIRE(InfSessionControlA(restored, &saved) == INF_OK && !memcmp(learned, reloaded, saved.used));
    learned[0] ^= 1;
    REQUIRE(InfSessionControlA(restored, &imported) == INF_MALFORMED);
    learned[0] ^= 1;
    REQUIRE(InfSessionControlA(restored, &saved) == INF_OK && !memcmp(learned, reloaded, saved.used));
    REQUIRE(InfReleaseSession(restored) == INF_OK);
    restored = NULL;
    REQUIRE(InfReleaseSession(session) == INF_OK);
    session = NULL;
    REQUIRE(InfReleaseModel(model) == INF_OK);
    model = NULL;
    free(initial); initial = NULL;
    free(reloaded); reloaded = NULL;
    free(learned); learned = NULL;
    printf("METRIC free_before=%lu free_model=%lu free_session=%lu free_released=%lu\n",
        (unsigned long)free_before, (unsigned long)free_model, (unsigned long)free_session,
        (unsigned long)AvailMem(MEMF_ANY));
    printf("METRIC ticks=%u eclock_hz=%lu sync=%llu sync_worst=%llu async=%llu async_worst=%llu learning_bytes=%lu\n",
        total, (unsigned long)hz, (unsigned long long)elapsed[0], (unsigned long long)worst[0],
        (unsigned long long)elapsed[1], (unsigned long long)worst[1], (unsigned long)saved.used);
    puts("PASS seeded sync/async replay and learned-only import with malformed-state rollback");
    result = 0;
cleanup:
    if (async) InfCloseContext(async);
    if (restored) InfReleaseSession(restored);
    if (session) InfReleaseSession(session);
    if (model) InfReleaseModel(model);
    free(initial);
    free(reloaded);
    free(learned);
    if (timer_open) CloseDevice(&timer->tr_node);
    if (timer) DeleteIORequest(&timer->tr_node);
    if (port) DeleteMsgPort(port);
    if (plan) fclose(plan);
    if (FindTask(NULL)->tc_SigAlloc != initial_signals)
        result = 20;
    return result;
}

static int compare_d3(const void *bytes, ULONG length, const char *control_path)
{
    const ULONG initial_signals = FindTask(NULL)->tc_SigAlloc;
    ULONG control_length;
    void *control = read_model(control_path, &control_length);
    struct AgentAsyncLimits limits = {2, 2, 1, 0, 0, 0};
    struct AgentAsync *context = NULL;
    struct AgentCognitive *cog = NULL;
    int result = 20;
    REQUIRE(control && AgentAsyncOpen(&limits, &context) == AGENT_OK);
    struct AgentCognitiveModel model = {.mode = AGENT_COG_TEMPORAL,
        .artifact = bytes, .artifact_bytes = length};
    LONG status = AgentCogOpen(context, &model, &cog);
    printf("D3 original status=%ld\n", (long)status);
    REQUIRE(status == AGENT_COG_UNSUPPORTED && !cog);
    model.artifact = control;
    model.artifact_bytes = control_length;
    status = AgentCogOpen(context, &model, &cog);
    printf("D3 synthetic status=%ld\n", (long)status);
    REQUIRE(status == AGENT_OK && cog);
    REQUIRE(AgentCogClose(cog) == AGENT_OK);
    cog = NULL;
    REQUIRE(AgentAsyncClose(context) == AGENT_OK);
    context = NULL;
    puts("PASS D3 tensor-width rejection and same-context synthetic control");
    result = 0;
cleanup:
    if (cog) AgentCogClose(cog);
    if (context) AgentAsyncClose(context);
    free(control);
    if (FindTask(NULL)->tc_SigAlloc != initial_signals)
        result = 20;
    return result;
}

int main(int argc, char **argv)
{
    if (argc != 4)
        return 20;
    ULONG length;
    void *bytes = read_model(argv[1], &length);
    InferenceBase = OpenLibrary((CONST_STRPTR)"inference.library", INF_E4_VERSION);
    AgentsBase = OpenLibrary((CONST_STRPTR)"agents.library", 3);
    int result = bytes && InferenceBase && AgentsBase ?
        seeded_snn(bytes, length, argv[2]) || compare_d3(bytes, length, argv[3]) : 20;
    if (AgentsBase) CloseLibrary(AgentsBase);
    if (InferenceBase) CloseLibrary(InferenceBase);
    free(bytes);
    return result ? 20 : 0;
}
