/* The surface of the river: waves, wakes and the reflection of the town. */
#ifndef LAUNCHER_RIVER_H
#define LAUNCHER_RIVER_H

#include "town.h"

void river_step(float step);
/* Call before drawing a picture of this width. */
void river_ready(int width);
/* Pushes the surface at a point of the window. */
void river_touch(float x, float y, float force);
/* A push with drops and a sound. */
void river_splash(float x, float y);
/* How far a wave moves the reflection sideways, `depth` units below the quay. */
float river_wave(float depth, float seconds);
/* How many pixels beyond a clip its reflection can sample. Valid after river_ready. */
int river_margin(void);
/* Whether what floats at `y`, or its mirrored picture, can show in the clip. Near the waterline, within `overlap`
 * units, both can. */
int water_side(const Gfx* g, float y, float overlap, int mirrored);
/* Mirrors the picture above the quay. */
void river_draw(Gfx* g);
/* The same, from stable copies of the rows above the waterline while the foreground is being drawn. */
void river_draw_from(Gfx* g, u32* const* rows);

#endif
