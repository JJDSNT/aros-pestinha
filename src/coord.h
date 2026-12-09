/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef KITTY_COORD_H
#define KITTY_COORD_H
#include "kitty.h"

enum KittyAction { TICK_FREE, TICK_HELD, PET };
enum KittyMode { DIRECT, D1, D2, D2_PROBE };
struct Coordinator;
int kitty_apply(struct Kitty *kitty, enum KittyAction action);
struct Coordinator *coord_open(struct Kitty *kitty, enum KittyMode mode);
int coord_apply(struct Coordinator *coord, enum KittyAction action);
unsigned long coord_signal(struct Coordinator *coord);
int coord_pump(struct Coordinator *coord);
int coord_probe(struct Coordinator *coord, unsigned tick);
int coord_close(struct Coordinator *coord);
#endif
