/* A mallard and a family of swans on the river. */
#ifndef LAUNCHER_WATERFOWL_H
#define LAUNCHER_WATERFOWL_H

#include "town.h"

#define SWANS 5
#define DUCK_Y 698.0f

void mallard_draw(Gfx* g);
void swans_draw(Gfx* g);

float duck_x(float seconds);
float swan_x(int i, float seconds);
float swan_y(int i, float seconds);
/* Returns -1 where no swan is. */
int swan_at(float x, float y);

/* They answer a click. */
void duck_call(void);
void swan_call(int i);

/* The wakes they leave at a time. */
void waterfowl_wake(float seconds);
void waterfowl_step(float step);

#endif
