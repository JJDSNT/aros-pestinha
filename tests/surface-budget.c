/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <graphics/layers.h>
#include <intuition/intuition.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <stdio.h>

int main(void)
{
    struct Window *windows[4];
    unsigned count = 0;
    struct Screen *screen = LockPubScreen(NULL);
    if (!screen)
        return 20;
    while (count < sizeof windows / sizeof windows[0]) {
        struct Window *window = OpenWindowTags(NULL, WA_CustomScreen, (IPTR)screen,
            WA_Left, 0, WA_Top, 0, WA_Width, screen->Width, WA_Height, screen->Height,
            WA_Borderless, TRUE, WA_Activate, FALSE, WA_AlphaSurface, TRUE, TAG_DONE);
        if (!window)
            break;
        if (!(window->WLayer->Flags & LAYERCOMPOSITED)) {
            CloseWindow(window);
            break;
        }
        windows[count++] = window;
    }
    printf("budget fixture holds %u full-screen surfaces\n", count);
    fflush(stdout);
    Delay(200);
    while (count)
        CloseWindow(windows[--count]);
    UnlockPubScreen(NULL, screen);
    puts("budget fixture released");
    return 0;
}
