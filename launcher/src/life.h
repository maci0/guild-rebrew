/* What moves in the town: people, animals, boats, sails and flags. */
#ifndef LAUNCHER_LIFE_H
#define LAUNCHER_LIFE_H

#include "town.h"

void life_hills(Gfx* g);
void life_back(Gfx* g);
void life_front(Gfx* g, const Arms* arms);
void life_river(Gfx* g, const Arms* arms);
void life_ship(Gfx* g, const Arms* arms, float x, float y, float seconds);
void life_bank(Gfx* g, float seconds);
/* Boats, swans and fish stir the river. Call once for each step of time. */
void life_stir(float step);
/* A flock leaves the church tower. */
void life_doves(void);
void life_free(void);

#endif
