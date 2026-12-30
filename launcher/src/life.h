/* What moves in the town: people, animals, boats, sails and flags. */
#ifndef LAUNCHER_LIFE_H
#define LAUNCHER_LIFE_H

#include "town.h"

void life_hills(Gfx* g);
void life_back(Gfx* g);
void life_front(Gfx* g, ArmsPaint* paint);
void life_river(Gfx* g);
/* Call before drawing. */
void life_ready(const Arms* arms);
void life_pier(Gfx* g, float seconds);
void life_bank(Gfx* g, float seconds);
/* Continuous wakes are sampled at a fixed rate. Clicks and splashes are immediate. */
void life_wake(float seconds);
void life_stir(float step);
/* A flock leaves the church tower. */
void life_doves(void);
void life_free(void);
int life_at(float x, float y);
int life_window_at(float x, float y);
void life_click(int what, float x, float y);

#endif
