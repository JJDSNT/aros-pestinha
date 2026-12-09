/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef KITTY_H
#define KITTY_H
struct Kitty {
    unsigned age;
    unsigned happy;
    int x;
    int direction;
};
int kitty_step(struct Kitty *kitty, int held);
void kitty_pet(struct Kitty *kitty);
void kitty_draw(const struct Kitty *kitty, unsigned char *pixels, int alpha);
enum { KITTY_WIDTH = 140, KITTY_HEIGHT = 112 };
#endif
