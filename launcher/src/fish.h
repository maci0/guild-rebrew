/* A fish leaps from the river now and then. */
#ifndef LAUNCHER_FISH_H
#define LAUNCHER_FISH_H

#include "town.h"

void fish_draw(Gfx* g);
int fish_at(float x, float y);
/* Turns a leaping fish to gold. */
void fish_gild(void);
/* The heron scares one up at the bank. */
void fish_flee(void);
void fish_step(float step);

#endif
