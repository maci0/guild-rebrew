/* The comet, and with it the dragon and the black hole. */
#ifndef LAUNCHER_HEAVENS_H
#define LAUNCHER_HEAVENS_H

#include "town.h"

/* Prepares what does not change. Call it before threads draw. */
void heavens_ready(void);
void heavens_draw(Gfx* g);
int heavens_at(float x, float y);
void heavens_click(int what, float x);
/* Returns 1 at the moment the hole begins to close. */
int heavens_step(float step);
void heavens_free(void);

#endif
