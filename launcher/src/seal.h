/* The wax seal that starts the game: a relief of the arms, lit from where the mouse is. */
#ifndef LAUNCHER_SEAL_H
#define LAUNCHER_SEAL_H

#include "arms.h"

#define SEAL_R 84.0f

/* Models the wax. The picture melts from the last shape into this one as `melt` runs from 0 to 1. */
int seal_shape(float zoom, const Arms* arms, const char* legend);
/* A drop of molten wax that spreads as `t` runs from 0 to 1. The next seal_shape() stamps it. */
void seal_pour(float t);
/* Light the wax before dispatching any draws. The lamp is relative to the seal in units. */
void seal_light(Point light, float melt, float glow);
void seal_draw(Gfx* g, float cx, float cy, float press);
void seal_ribbon(Gfx* g, float cx, float cy, const Arms* arms, float seconds);
int seal_hit(float dx, float dy);
void seal_free(void);

#endif
