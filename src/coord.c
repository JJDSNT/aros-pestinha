/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "coord.h"
#include <stdio.h>
#include <stdlib.h>

int kitty_apply(struct Kitty *kitty, enum KittyAction action)
{
    if (action == PET) {
        kitty_pet(kitty);
        return 0;
    }
    return kitty_step(kitty, action == TICK_HELD);
}

#ifdef KITTY_AGENTS
#include <proto/agents.h>
#include <proto/exec.h>

struct Library *AgentsBase;
enum { KITTY_CAPABILITY = 1, LOCAL_OBSERVATION = 1 };
struct Coordinator {
    struct Kitty *kitty;
    struct Agent *visual, *probe;
    struct AgentAsync *async;
    struct MsgPort *visual_port, *probe_port;
    struct AgentPacket *held;
    ULONG probe_id;
    int visual_bound, probe_bound, visual_dx, failed;
};

static enum AgentDecision decide(APTR data, const struct AgentObservation *obs,
                                struct AgentAction *action)
{
    (void)data;
    if (obs->kind != LOCAL_OBSERVATION || obs->value < TICK_FREE || obs->value > PET)
        return AGENT_BAD_OBSERVATION;
    *action = (struct AgentAction){KITTY_CAPABILITY, obs->value};
    return AGENT_PROPOSE;
}

static BOOL valid(APTR data, const struct AgentAction *action)
{
    (void)data;
    return action->capability == KITTY_CAPABILITY &&
           action->argument >= TICK_FREE && action->argument <= PET;
}

static enum AgentEffect invoke(APTR data, const struct AgentAction *action)
{
    struct Coordinator *coord = data;
    coord->visual_dx = kitty_apply(coord->kitty, action->argument);
    return AGENT_EFFECT_APPLIED;
}

static int bind_member(struct Coordinator *coord, struct MsgPort **port,
                       struct Agent **agent, int *bound, struct AgentConfig *config)
{
    *port = CreateMsgPort();
    if (!*port || AgentAsyncBind(coord->async, *port, 1) != AGENT_OK)
        return 0;
    *bound = 1;
    return AgentAsyncCreate(coord->async, *port, config, 1, agent) == AGENT_OK;
}

struct Coordinator *coord_open(struct Kitty *kitty, enum KittyMode mode)
{
    AgentsBase = OpenLibrary((CONST_STRPTR)"agents.library", mode == D1 ? 1 : 2);
    if (!AgentsBase)
        return NULL;
    struct Coordinator *coord = calloc(1, sizeof *coord);
    if (!coord) {
        CloseLibrary(AgentsBase);
        return NULL;
    }
    coord->kitty = kitty;
    struct AgentConfig config = { .objective = AGENT_MAINTENANCE, .decide = decide,
        .capability = KITTY_CAPABILITY, .validate = valid, .authorize = valid,
        .invoke = invoke, .capability_context = coord };
    int ok;
    if (mode == D1) {
        ok = AgentCreate(&config, &coord->visual) == AGENT_OK;
    } else {
        struct AgentAsyncLimits limits = {2, 2, 2, 0, 0, 0};
        config.invoke = NULL;
        ok = AgentAsyncOpen(&limits, &coord->async) == AGENT_OK &&
            bind_member(coord, &coord->visual_port, &coord->visual, &coord->visual_bound, &config);
        if (ok && mode == D2_PROBE)
            ok = bind_member(coord, &coord->probe_port, &coord->probe, &coord->probe_bound, &config);
    }
    if (ok)
        return coord;
    coord_close(coord);
    return NULL;
}

unsigned long coord_signal(struct Coordinator *coord)
{
    return coord->async ? AgentAsyncSignal(coord->async) : 0;
}

int coord_pump(struct Coordinator *coord)
{
    return coord->async && AgentAsyncPump(coord->async, 4) == AGENT_MORE;
}

int coord_apply(struct Coordinator *coord, enum KittyAction action)
{
    const struct AgentObservation obs = {LOCAL_OBSERVATION, action};
    if (!coord->async) {
        if (AgentStep(coord->visual, &obs) == AGENT_APPLIED)
            return coord->visual_dx;
    } else {
        ULONG id;
        if (AgentAsyncSubmit(coord->visual, &obs, &id) == AGENT_PENDING) {
            /* Local provider on this task. No wait or synchronous external call. */
            struct AgentPacket *work = (void *)GetMsg(coord->visual_port);
            if (work) {
                work->value = kitty_apply(coord->kitty, work->action.argument);
                work->effect = AGENT_EFFECT_APPLIED;
                ReplyMsg(&work->message);
                coord_pump(coord);
                struct AgentAsyncResult outcome;
                if (AgentAsyncInspect(coord->async, id, &outcome) == AGENT_OK &&
                    outcome.quiescent && outcome.effect == AGENT_EFFECT_APPLIED &&
                    AgentAsyncRelease(coord->async, id) == AGENT_OK)
                    return outcome.value;
            }
        }
    }
    coord->failed = 1;
    return 0;
}

static int expect_probe(struct Coordinator *coord, LONG outcome,
                        enum AgentEffect effect, int quiescent)
{
    struct AgentAsyncResult value;
    return AgentAsyncInspect(coord->async, coord->probe_id, &value) == AGENT_OK &&
        value.outcome == outcome && value.effect == effect && !!value.quiescent == quiescent;
}

static int cancel_probe(struct Coordinator *coord)
{
    if (AgentAsyncCancel(coord->async, coord->probe_id) != AGENT_OK)
        return 0;
    struct AgentPacket *cancel = (void *)GetMsg(coord->probe_port);
    if (!cancel)
        return 0;
    ReplyMsg(&cancel->message);
    coord_pump(coord);
    return expect_probe(coord, AGENT_CANCELLED, AGENT_EFFECT_UNKNOWN, 0);
}

static void return_held(struct Coordinator *coord)
{
    coord->held->effect = AGENT_EFFECT_ABSENT;
    ReplyMsg(&coord->held->message);
    coord->held = NULL;
    coord_pump(coord);
}

int coord_probe(struct Coordinator *coord, unsigned tick)
{
    const struct AgentObservation obs = {LOCAL_OBSERVATION, PET};
    ULONG other;
    int ok = !coord->failed;
    if (!coord->probe)
        return ok;
    switch (tick) {
    case 2:
        ok = AgentAsyncSubmit(coord->probe, &obs, &coord->probe_id) == AGENT_PENDING;
        if (ok)
            coord->held = (void *)GetMsg(coord->probe_port);
        ok = ok && coord->held && expect_probe(coord, AGENT_PENDING, AGENT_EFFECT_UNKNOWN, 0);
        printf("probe tick=%u pending=%d\n", tick, ok);
        break;
    case 12:
        ok = AgentAsyncSubmit(coord->probe, &obs, &other) == AGENT_FULL;
        printf("probe tick=%u saturated=%d\n", tick, ok);
        break;
    case 20:
        ok = cancel_probe(coord);
        printf("probe tick=%u cancelled_nonquiescent=%d\n", tick, ok);
        break;
    case 30:
        if (coord->held)
            return_held(coord);
        ok = expect_probe(coord, AGENT_CANCELLED, AGENT_EFFECT_ABSENT, 1) &&
            AgentAsyncSubmit(coord->probe, &obs, &other) == AGENT_FULL;
        printf("probe tick=%u late_reply_quiescent_retained=%d\n", tick, ok);
        break;
    case 40:
        ok = AgentAsyncRelease(coord->async, coord->probe_id) == AGENT_OK;
        if (ok)
            coord->probe_id = 0;
        printf("probe tick=%u released=%d\n", tick, ok);
        break;
    case 42:
        ok = AgentAsyncSubmit(coord->probe, &obs, &coord->probe_id) == AGENT_PENDING;
        if (ok) {
            coord->held = (void *)GetMsg(coord->probe_port);
            ok = coord->held != NULL;
        }
        if (ok) {
            return_held(coord);
            ok = expect_probe(coord, AGENT_FAILED_NO_EFFECT, AGENT_EFFECT_ABSENT, 1) &&
                AgentAsyncRelease(coord->async, coord->probe_id) == AGENT_OK;
            if (ok)
                coord->probe_id = 0;
        }
        printf("probe tick=%u readmitted=%d\n", tick, ok);
        break;
    }
    if (tick == 2 || tick == 12 || tick == 20 || tick == 30 || tick == 40 || tick == 42)
        fflush(stdout);
    return ok && !coord->failed;
}

static int close_member(struct AgentAsync *context, struct Agent *agent,
                        struct MsgPort *port, int bound)
{
    if (agent && AgentAsyncEnd(agent, TRUE) != AGENT_OK)
        return 0;
    if (bound && AgentAsyncBind(context, port, 0) != AGENT_OK)
        return 0;
    if (port)
        DeleteMsgPort(port);
    return 1;
}

int coord_close(struct Coordinator *coord)
{
    if (coord->probe_id) {
        if (coord->held) {
            if (expect_probe(coord, AGENT_PENDING, AGENT_EFFECT_UNKNOWN, 0) &&
                !cancel_probe(coord))
                return 0;
            return_held(coord);
        }
        if (!expect_probe(coord, AGENT_CANCELLED, AGENT_EFFECT_ABSENT, 1) ||
            AgentAsyncRelease(coord->async, coord->probe_id) != AGENT_OK)
            return 0;
        puts("probe: close drained pending work");
    }
    if (coord->async) {
        if (!close_member(coord->async, coord->probe, coord->probe_port, coord->probe_bound) ||
            !close_member(coord->async, coord->visual, coord->visual_port, coord->visual_bound) ||
            AgentAsyncClose(coord->async) != AGENT_OK)
            return 0;
    } else if (coord->visual &&
        (AgentStop(coord->visual) != AGENT_OK || AgentDestroy(coord->visual) != AGENT_OK)) {
        return 0;
    }
    CloseLibrary(AgentsBase);
    free(coord);
    return 1;
}
#else

struct Coordinator *coord_open(struct Kitty *kitty, enum KittyMode mode)
{
    (void)kitty;
    (void)mode;
    return NULL;
}
int coord_apply(struct Coordinator *coord, enum KittyAction action)
{
    (void)coord;
    (void)action;
    return 0;
}
unsigned long coord_signal(struct Coordinator *coord) { (void)coord; return 0; }
int coord_pump(struct Coordinator *coord) { (void)coord; return 0; }
int coord_probe(struct Coordinator *coord, unsigned tick) { (void)coord; (void)tick; return 1; }
int coord_close(struct Coordinator *coord) { (void)coord; return 1; }
#endif
