/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <intuition/intuition.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <stdio.h>

int main(void)
{
    struct Window *window = OpenWindowTags(NULL, WA_Title, (IPTR)"Input witness",
        WA_Left, 55, WA_Top, 44, WA_Width, 280, WA_Height, 230,
        WA_Activate, TRUE, WA_DragBar, TRUE, WA_DepthGadget, TRUE,
        WA_SmartRefresh, TRUE, WA_IDCMP, IDCMP_MOUSEBUTTONS | IDCMP_ACTIVEWINDOW |
        IDCMP_INACTIVEWINDOW, TAG_DONE);
    if (!window)
        return 20;
    puts("witness ready");
    fflush(stdout);
    for (int i = 0; i < 180; ++i) {
        struct IntuiMessage *message;
        while ((message = (void *)GetMsg(window->UserPort))) {
            if (message->Class == IDCMP_MOUSEBUTTONS && message->Code == SELECTDOWN)
                printf("witness press screen=%d,%d\n", window->LeftEdge + message->MouseX,
                    window->TopEdge + message->MouseY);
            if (message->Class == IDCMP_INACTIVEWINDOW)
                puts("witness inactive");
            ReplyMsg(&message->ExecMessage);
            fflush(stdout);
        }
        Delay(5);
    }
    CloseWindow(window);
    return 0;
}
