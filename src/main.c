/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <devices/timer.h>
#include <dos/dos.h>
#include <intuition/intuition.h>
#include <graphics/layers.h>
#include <cybergraphx/cybergraphics.h>
#include <proto/cybergraphics.h>
#include <proto/exec.h>
#include <proto/graphics.h>
#include <proto/intuition.h>
#include <proto/layers.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "coord.h"

struct Library *CyberGfxBase;
static unsigned char frame[KITTY_WIDTH * KITTY_HEIGHT * 4];
enum Mode { AUTO, ALPHA, PLAIN };
struct Position { int x, y; };
struct Snapshot { struct Position pos; struct Kitty kitty; };

static struct Snapshot load_snapshot(const char *path)
{
    struct Snapshot snapshot = { {90, 68}, {.direction = 1} };
    FILE *file = fopen(path, "r");
    if (!file)
        return snapshot;

    char line[100], extra;
    long x, y, phase = 0, offset = 0, direction = 1;
    int valid = 0;
    if (fgets(line, sizeof line, file) && fgetc(file) == EOF) {
        valid = sscanf(line, "KITTY2 kitty %6ld %6ld %4ld %4ld %4ld %c",
                       &x, &y, &phase, &offset, &direction, &extra) == 5;
        if (!valid) {
            phase = offset = 0;
            direction = 1;
            valid = sscanf(line, "KITTY1 %6ld %6ld %c", &x, &y, &extra) == 2;
            if (valid)
                puts("preferences: migrated KITTY1");
        }
    }
    if (valid && x >= 0 && x <= 32767 && y >= 0 && y <= 32767 &&
        phase >= 0 && phase < 160 && offset >= -9 && offset <= 9 &&
        (direction == 1 || direction == -1)) {
        snapshot.pos = (struct Position){x, y};
        snapshot.kitty = (struct Kitty){.age = phase, .x = offset, .direction = direction};
    } else {
        puts("preferences: invalid, using defaults");
    }
    fclose(file);
    return snapshot;
}

static int save_snapshot(const char *path, struct Position pos, const struct Kitty *kitty)
{
    char temp[264], previous[264];
    if (strlen(path) > 250)
        return 0;
    snprintf(temp, sizeof temp, "%s.new", path);
    snprintf(previous, sizeof previous, "%s.prev", path);
    FILE *file = fopen(temp, "w");
    if (!file)
        return 0;
    int written = fprintf(file, "KITTY2 kitty %d %d %u %d %d\n", pos.x, pos.y,
        kitty->age, kitty->x, kitty->direction) > 0;
    if (fclose(file) || !written)
        return 0;
    if (rename(temp, path) == 0)
        return 1;
    remove(previous);
    if (rename(path, previous))
        return 0;
    if (rename(temp, path) == 0)
        return 1;
    rename(previous, path);
    return 0;
}

static struct Window *open_kitty(struct Screen *screen, struct Position pos, int alpha)
{
    struct Region *region = NULL;
    if (alpha) {
        struct Rectangle hit = { 27, 18, 120, 99 };
        struct Rectangle close = { 123, 8, 135, 20 };
        region = NewRegion();
        if (!region || !OrRectRegion(region, &hit) || !OrRectRegion(region, &close)) {
            if (region)
                DisposeRegion(region);
            return NULL;
        }
    }
    struct Window *window = OpenWindowTags(NULL,
        WA_CustomScreen, (IPTR)screen, WA_Title, (IPTR)"Kitty",
        WA_Left, pos.x, WA_Top, pos.y, WA_InnerWidth, KITTY_WIDTH,
        WA_InnerHeight, KITTY_HEIGHT, WA_Borderless, alpha,
        WA_DragBar, !alpha, WA_DepthGadget, !alpha, WA_CloseGadget, !alpha,
        WA_Activate, FALSE, WA_ReportMouse, TRUE, WA_SimpleRefresh, TRUE,
        WA_RMBTrap, TRUE,
        WA_IDCMP, IDCMP_CLOSEWINDOW | IDCMP_REFRESHWINDOW | IDCMP_MOUSEBUTTONS |
                  IDCMP_MOUSEMOVE | IDCMP_RAWKEY,
        alpha ? WA_AlphaSurface : TAG_IGNORE, TRUE,
        alpha ? WA_InputRegion : TAG_IGNORE, (IPTR)region, TAG_DONE);
    if (region)
        DisposeRegion(region);
    if (alpha && window && !(window->WLayer->Flags & LAYERCOMPOSITED)) {
        CloseWindow(window);
        return NULL;
    }
    return window;
}

static void draw(const struct Kitty *kitty, struct Window *window, int alpha)
{
    kitty_draw(kitty, frame, alpha);
    WritePixelArray(frame, 0, 0, KITTY_WIDTH * 4, window->RPort,
        window->BorderLeft, window->BorderTop, KITTY_WIDTH, KITTY_HEIGHT, RECTFMT_ARGB);
}

static int run_kitty(enum Mode mode, const char *path, unsigned limit, enum KittyMode execution)
{
    struct Task *owner = FindTask(NULL);
    ULONG initial_signals = owner->tc_SigAlloc;
    struct Snapshot snapshot = load_snapshot(path);
    struct Position pos = snapshot.pos;
    struct Kitty kitty = snapshot.kitty;
    struct Coordinator *coord = NULL;
    uint32_t trace = 2166136261u;
    int failed = 0;
    struct MsgPort *port = CreateMsgPort();
    struct timerequest *timer = port ? (void *)CreateIORequest(port, sizeof *timer) : NULL;
    int timer_open = timer && !OpenDevice((CONST_STRPTR)TIMERNAME, UNIT_MICROHZ, &timer->tr_node, 0);
    struct Screen *screen = LockPubScreen(NULL);
    struct Window *window = NULL;
    int alpha = 0, result = 20;
    if (!screen || !timer_open)
        goto cleanup;
    if (pos.x + KITTY_WIDTH + 16 > screen->Width || pos.y + KITTY_HEIGHT + 24 > screen->Height)
        pos = (struct Position){ 0, 0 };
    if (mode != PLAIN) {
        window = open_kitty(screen, pos, 1);
        alpha = window != NULL;
        if (!alpha)
            puts("alpha: composited window unavailable");
    }
    if (!window && mode != ALPHA)
        window = open_kitty(screen, pos, 0);
    if (!window)
        goto cleanup;
    printf("profile=%s\n", alpha ? "alpha" : "plain");
    fflush(stdout);
    if (execution != DIRECT) {
        coord = coord_open(&kitty, execution);
        if (!coord) {
            puts("agents: requested mode unavailable");
            goto cleanup;
        }
    }
    printf("character=kitty execution=%d phase=%u offset=%d direction=%d\n",
        execution, kitty.age, kitty.x, kitty.direction);
    unsigned ticks = 0;
    int done = 0, held = 0, hidden = 0;
    int drag_x = 0, drag_y = 0;
    unsigned presses = 0, refreshes = 0, drags = 0, hides = 0, restores = 0;
    printf("initial=%d,%d active=%d\n", window->LeftEdge, window->TopEdge,
        !!(window->Flags & WFLG_WINDOWACTIVE));
    fflush(stdout);
    draw(&kitty, window, alpha);
    ULONG signals = (1UL << port->mp_SigBit) |
        (1UL << window->UserPort->mp_SigBit) | SIGBREAKF_CTRL_C;
    if (coord)
        signals |= coord_signal(coord);
    int more = 0;
    while (!done) {
        timer->tr_node.io_Command = TR_ADDREQUEST;
        timer->tr_time.tv_secs = 0;
        timer->tr_time.tv_micro = 50000;
        SendIO(&timer->tr_node);
        while (!done) {
            ULONG status = more ? SetSignal(0, signals) & signals : Wait(signals);
            if (coord)
                more = coord_pump(coord);
            else
                more = 0;
            if (status & SIGBREAKF_CTRL_C)
                done = 1;
            struct IntuiMessage *message;
            unsigned batch = 0;
            while (!done && batch < 8 && (message = (void *)GetMsg(window->UserPort))) {
                ++batch;
                ULONG kind = message->Class;
                UWORD code = message->Code;
                int mx = message->MouseX, my = message->MouseY;
                ReplyMsg(&message->ExecMessage);
                if (kind == IDCMP_CLOSEWINDOW || (kind == IDCMP_RAWKEY && code == 0x45))
                    done = 1;
                if (kind == IDCMP_REFRESHWINDOW) {
                    ++refreshes;
                    BeginRefresh(window);
                    draw(&kitty, window, alpha);
                    EndRefresh(window, TRUE);
                }
                if (kind == IDCMP_MOUSEBUTTONS && code == MENUDOWN)
                    done = 1;
                if (kind == IDCMP_MOUSEBUTTONS && code == SELECTDOWN) {
                    if (alpha && mx >= 123 && mx <= 135 && my >= 8 && my <= 20) {
                        done = 1;
                        continue;
                    }
                    ++presses;
                    if (execution == D2_PROBE) {
                        printf("interaction tick=%u\n", ticks);
                        fflush(stdout);
                    }
                    held = 1;
                    drag_x = mx;
                    drag_y = my;
                    if (coord)
                        coord_apply(coord, PET);
                    else
                        kitty_apply(&kitty, PET);
                }
                if (kind == IDCMP_MOUSEBUTTONS && code == SELECTUP)
                    held = 0;
                if (kind == IDCMP_MOUSEMOVE && held && alpha &&
                    (mx != drag_x || my != drag_y)) {
                    int dx = mx - drag_x, dy = my - drag_y;
                    if (window->LeftEdge + dx >= 0 && window->TopEdge + dy >= 0 &&
                        window->LeftEdge + window->Width + dx <= screen->Width &&
                        window->TopEdge + window->Height + dy <= screen->Height) {
                        MoveWindow(window, dx, dy);
                        ++drags;
                    }
                }
                if ((kind == IDCMP_RAWKEY && code == 0x25) ||
                    (kind == IDCMP_MOUSEBUTTONS && code == MIDDLEDOWN)) {
                    if (!hidden && HideWindow(window)) {
                        hidden = 40;
                        ++hides;
                    }
                }
            }
            more |= batch == 8;
            if (CheckIO(&timer->tr_node))
                break;
        }
        if (!CheckIO(&timer->tr_node))
            AbortIO(&timer->tr_node);
        WaitIO(&timer->tr_node);
        if (!done) {
            if (hidden && --hidden == 0) {
                if (ShowWindow(window, WINDOW_FRONTMOST))
                    ++restores;
                draw(&kitty, window, alpha);
            }
            enum KittyAction action = held ? TICK_HELD : TICK_FREE;
            int dx = coord ? coord_apply(coord, action) : kitty_apply(&kitty, action);
            trace = (trace ^ (uint32_t)kitty.age) * 16777619u;
            trace = (trace ^ (uint32_t)kitty.happy) * 16777619u;
            trace = (trace ^ (uint32_t)(dx + 1)) * 16777619u;
            if (dx && !hidden && window->LeftEdge + dx >= 0 &&
                window->LeftEdge + window->Width + dx <= screen->Width)
                MoveWindow(window, dx, 0);
            if (!hidden)
                draw(&kitty, window, alpha);
            ++ticks;
            if (coord && !coord_probe(coord, ticks)) {
                failed = 1;
                done = 1;
            }
            if (limit && ticks == limit)
                done = 1;
        }
    }
    pos = (struct Position){ window->LeftEdge, window->TopEdge };
    printf("position=%d,%d ticks=%u\n", pos.x, pos.y, ticks);
    printf("input presses=%u drags=%u refresh=%u hide=%u restore=%u\n",
        presses, drags, refreshes, hides, restores);
    printf("trace=%08lx ticks=%u\n", (unsigned long)trace, ticks);
    if (!failed) {
        if (save_snapshot(path, pos, &kitty))
            result = 0;
        else
            puts("preferences: save failed");
    }

cleanup:
    if (coord && !coord_close(coord)) {
        puts("agents: teardown failed");
        result = 20;
    }
    if (window)
        CloseWindow(window);
    if (screen)
        UnlockPubScreen(NULL, screen);
    if (timer_open)
        CloseDevice(&timer->tr_node);
    if (timer)
        DeleteIORequest(&timer->tr_node);
    if (port)
        DeleteMsgPort(port);
    int balanced = owner->tc_SigAlloc == initial_signals;
    if (!balanced)
        result = 20;
    printf("closed window/screen/timer/request/port signals_balanced=%d rc=%d\n",
        balanced, result);
    return result;
}

int main(int argc, char **argv)
{
    enum Mode mode = AUTO;
    const char *path = "ENVARC:Kitty.prefs";
    unsigned limit = 0;
    enum KittyMode execution = DIRECT;
    if (argc > 1) {
        if (!strcmp(argv[1], "alpha"))
            mode = ALPHA;
        else if (!strcmp(argv[1], "plain"))
            mode = PLAIN;
        else if (strcmp(argv[1], "auto")) {
            puts("Usage: Kitty [auto|alpha|plain] [prefs-file] [test-ticks] [direct|d1|d2|d2-probe]");
            return 20;
        }
    }
    if (argc > 2)
        path = argv[2];
    if (argc > 3)
        limit = strtoul(argv[3], NULL, 10);
    if (argc > 4) {
        if (!strcmp(argv[4], "d1"))
            execution = D1;
        else if (!strcmp(argv[4], "d2"))
            execution = D2;
        else if (!strcmp(argv[4], "d2-probe"))
            execution = D2_PROBE;
        else if (strcmp(argv[4], "direct"))
            return 20;
    }
    CyberGfxBase = OpenLibrary((CONST_STRPTR)"cybergraphics.library", 0);
    if (!CyberGfxBase)
        return 20;
    int result = run_kitty(mode, path, limit, execution);
    CloseLibrary(CyberGfxBase);
    return result;
}
