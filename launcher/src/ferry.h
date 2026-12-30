/* A ferryman stands at the oar and brings a traveler across. */
#ifndef LAUNCHER_FERRY_H
#define LAUNCHER_FERRY_H

#include "town.h"

#define FERRY_Y (WATER_Y + 62.0f)

void ferry_draw(Gfx* g);
float ferry_x(float seconds);
/* The ferryman rows faster for a while. */
void ferry_hurry(void);
/* The wakes of the hull and the oar at a time. */
void ferry_wake(float seconds);
void ferry_step(float step);

#endif
