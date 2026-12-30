/* The black hole that opens in place of the moon. */
#ifndef LAUNCHER_BLACK_HOLE_H
#define LAUNCHER_BLACK_HOLE_H

#include "town.h"

/* Opens it for some seconds. */
void hole_summon(void);
/* How open it is, 0 to 1. */
float hole_pull(void);
/* Bends the finished picture around it. */
void hole_bend(Gfx* g);
/* Returns 1 at the moment it begins to close. */
int hole_step(float step);
void hole_free(void);

#endif
