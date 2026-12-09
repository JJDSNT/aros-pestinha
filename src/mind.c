/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "kitty.h"

int kitty_step(struct Kitty *kitty, int held)
{
    kitty->age = (kitty->age + 1) % 160;
    if (kitty->happy)
        --kitty->happy;
    if (held || kitty->age < 120)
        return 0;
    if (kitty->x < -8 || kitty->x > 8)
        kitty->direction = -kitty->direction;
    kitty->x += kitty->direction;
    return kitty->direction;
}

void kitty_pet(struct Kitty *kitty)
{
    kitty->happy = 20;
}
