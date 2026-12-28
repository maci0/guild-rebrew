#ifndef LAUNCHER_HEAVENS_H
#define LAUNCHER_HEAVENS_H

#include "town.h"

/* How far above the town the first picture starts, in units. */
#define FALL_H 520.0f

/* Paints the stars for the fall. Close them once the town is reached. */
int heavens_open(void);
/* The view `down` units above its place. */
void heavens_fall(Image* frame, const Image* stage, float down);
void heavens_close(void);
void heavens_sky(Gfx* g);
/* Bends the finished picture around the moon while the hole is open. */
void heavens_lens(Gfx* g);
void heavens_hole(void);
/* How open the hole is, 0 to 1. */
float heavens_pull(void);
/* Returns 1 at the moment the hole begins to close. */
int heavens_step(float step);
void heavens_free(void);

#endif
