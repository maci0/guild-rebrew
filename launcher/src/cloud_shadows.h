/* The shadows of clouds that drift over the town. */
#ifndef LAUNCHER_CLOUD_SHADOWS_H
#define LAUNCHER_CLOUD_SHADOWS_H

#include "gfx.h"

/* Whether they have been still for so long that it shows. */
int shadows_due(void);
/* Moves them on. Without memory of what has changed before, which is almost never, it returns 1. */
int shadows_cast(float power);
/* How much light is left in each cell, for art_shade. */
const u8* shadows_map(void);
/* Counts the calls of shadows_cast. */
u32 shadows_revision(void);
/* The cells under rows `y` to `end` of a picture. */
Box shadows_under(int picture, int y, int end);
/* Whether any of these cells changed after a revision. */
int shadows_changed(const Box* cells, u32 since);

#endif
