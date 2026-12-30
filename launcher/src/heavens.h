#ifndef LAUNCHER_HEAVENS_H
#define LAUNCHER_HEAVENS_H

#include "town.h"

/* Paints the stars for the fall. Close them once the town is reached. */
int heavens_open(void);
/* Place the town `dy` pixels down and move the clouds by the unrounded distance in scene units. */
void heavens_fall(Image* frame, const Image* stage, float down, int dy);
void heavens_close(void);
/* Prepares what does not change. Call it before threads draw. */
void heavens_ready(void);
void heavens_sky(Gfx* g);
int heavens_at(float x, float y);
void heavens_click(int what, float x);
void heavens_dragon(void);
/* Bends the finished picture around the moon while the hole is open. */
void heavens_lens(Gfx* g);
void heavens_hole(void);
/* How open the hole is, 0 to 1. */
float heavens_pull(void);
/* Returns 1 at the moment the hole begins to close. */
int heavens_step(float step);
void heavens_free(void);

#endif
