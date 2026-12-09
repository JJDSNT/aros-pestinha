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
#include "kitty.h"

struct Library *CyberGfxBase;
static unsigned char frame[KITTY_WIDTH * KITTY_HEIGHT * 4];
enum Mode { AUTO, ALPHA, PLAIN };
struct Position { int x, y; };

static struct Position load_position(const char *path)
{
    struct Position pos = { 90, 68 };
    FILE *file = fopen(path, "r");
    if (file) {
        char line[80], extra;
        long x, y;
        if (fgets(line, sizeof line, file) &&
            sscanf(line, "KITTY1 %6ld %6ld %c", &x, &y, &extra) == 2 &&
            fgetc(file) == EOF && x >= 0 && x <= 32767 && y >= 0 && y <= 32767) {
            pos.x = x;
            pos.y = y;
        } else {
            puts("preferences: invalid, using defaults");
        }
        fclose(file);
    }
    return pos;
}

static int save_position(const char *path, struct Position pos)
{
    char temp[264], previous[264];
    if (strlen(path) > 250)
        return 0;
    snprintf(temp, sizeof temp, "%s.new", path);
    snprintf(previous, sizeof previous, "%s.prev", path);
    FILE *file = fopen(temp, "w");
    if (!file)
        return 0;
    int written = fprintf(file, "KITTY1 %d %d\n", pos.x, pos.y) > 0;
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

static int run_kitty(enum Mode mode, const char *path, unsigned limit)
{
    struct Task *owner = FindTask(NULL);
    ULONG initial_signals = owner->tc_SigAlloc;
    struct Position pos = load_position(path);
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
    struct Kitty kitty = { .direction = 1 };
    unsigned ticks = 0;
    int done = 0, held = 0, hidden = 0;
    int drag_x = 0, drag_y = 0;
    unsigned presses = 0, refreshes = 0, drags = 0, hides = 0, restores = 0;
    printf("initial=%d,%d active=%d\n", window->LeftEdge, window->TopEdge,
        !!(window->Flags & WFLG_WINDOWACTIVE));
    fflush(stdout);
    draw(&kitty, window, alpha);
    while (!done) {
        timer->tr_node.io_Command = TR_ADDREQUEST;
        timer->tr_time.tv_secs = 0;
        timer->tr_time.tv_micro = 50000;
        SendIO(&timer->tr_node);
        while (!done) {
            ULONG status = Wait((1UL << port->mp_SigBit) |
                (1UL << window->UserPort->mp_SigBit) | SIGBREAKF_CTRL_C);
            if (status & SIGBREAKF_CTRL_C)
                done = 1;
            struct IntuiMessage *message;
            while ((message = (void *)GetMsg(window->UserPort))) {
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
                    held = 1;
                    drag_x = mx;
                    drag_y = my;
                    kitty_pet(&kitty);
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
            int dx = kitty_step(&kitty, held);
            if (dx && !hidden && window->LeftEdge + dx >= 0 &&
                window->LeftEdge + window->Width + dx <= screen->Width)
                MoveWindow(window, dx, 0);
            if (!hidden)
                draw(&kitty, window, alpha);
            if (++ticks == limit && limit)
                done = 1;
        }
    }
    pos = (struct Position){ window->LeftEdge, window->TopEdge };
    printf("position=%d,%d ticks=%u\n", pos.x, pos.y, ticks);
    printf("input presses=%u drags=%u refresh=%u hide=%u restore=%u\n",
        presses, drags, refreshes, hides, restores);
    if (save_position(path, pos))
        result = 0;
    else
        puts("preferences: save failed");

cleanup:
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
    if (argc > 1) {
        if (!strcmp(argv[1], "alpha"))
            mode = ALPHA;
        else if (!strcmp(argv[1], "plain"))
            mode = PLAIN;
        else if (strcmp(argv[1], "auto")) {
            puts("Usage: Kitty [auto|alpha|plain] [prefs-file] [test-ticks]");
            return 20;
        }
    }
    if (argc > 2)
        path = argv[2];
    if (argc > 3)
        limit = strtoul(argv[3], NULL, 10);
    CyberGfxBase = OpenLibrary((CONST_STRPTR)"cybergraphics.library", 0);
    if (!CyberGfxBase)
        return 20;
    int result = run_kitty(mode, path, limit);
    CloseLibrary(CyberGfxBase);
    return result;
}
