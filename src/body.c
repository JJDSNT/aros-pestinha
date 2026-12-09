/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "kitty.h"

static int oval(int x, int y, int cx, int cy, int rx, int ry)
{
    x -= cx;
    y -= cy;
    return x*x*ry*ry + y*y*rx*rx <= rx*rx*ry*ry;
}

void kitty_draw(const struct Kitty *kitty, unsigned char *pixels, int alpha)
{
    int bounce = kitty->happy ? -3 : (int)((kitty->age / 5) % 2);
    for (int y = 0; y < KITTY_HEIGHT; ++y) {
        for (int x = 0; x < KITTY_WIDTH; ++x) {
            int py = y - bounce;
            unsigned long color = alpha ? 0 : 0xff263445;
            if (oval(x, py, 73, 94, 49, 7))
                color = alpha ? 0x60081220 : 0xff162231;
            if (oval(x, py, 106, 75, 16, 8))
                color = 0xffd28558;
            if (oval(x, py, 67, 75, 39, 24))
                color = 0xffebad77;
            for (int side = 0; side < 2; ++side) {
                int ear = side ? 95 : 44;
                int dx = x - ear;
                if (py >= 19 && py < 51 && 2 * dx <= py - 18 && -2 * dx <= py - 18)
                    color = 0xffd28558;
                if (py >= 28 && py < 48 && 2 * dx <= py - 27 && -2 * dx <= py - 27)
                    color = 0xffe69c9a;
            }
            if (oval(x, py, 70, 57, 39, 27))
                color = 0xffffc994;
            if (oval(x, py, 70, 68, 22, 12))
                color = 0xffffe4c3;
            int eye = (kitty->happy || kitty->age % 40 < 3) ? 1 : 6;
            if (oval(x, py, 54, 55, 4, eye) || oval(x, py, 86, 55, 4, eye))
                color = 0xff263445;
            if (oval(x, py, 70, 64, 4, 3))
                color = 0xff96575c;
            if (kitty->happy && oval(x, py, 113, 23, 7, 7))
                color = 0xffe98794;
            if (alpha && oval(x, y, 129, 14, 6, 6)) {
                color = 0xff263445;
                if (oval(x, y, 129, 14, 3, 3) && (x - 129 == y - 14 || x - 129 == 14 - y))
                    color = 0xffffe4c3;
            }
            *pixels++ = color >> 24;
            *pixels++ = color >> 16;
            *pixels++ = color >> 8;
            *pixels++ = color;
        }
    }
}
