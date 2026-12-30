/* The near bank with its reeds, a heron, and what hides in the grass. */
#ifndef LAUNCHER_BANK_H
#define LAUNCHER_BANK_H

#include "town.h"

void bank_draw(Gfx* g);
int reeds_at(float x, float y);
int heron_at(float x, float y);
/* Butterflies or fireflies rise from this point. */
void meadow_stir(float x, float y);
void heron_strike(void);
void bank_step(float step);

#endif
