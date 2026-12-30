/* What moves in the town: people, animals, boats, sails and flags. Each has its own file. This one puts them
 * together layer by layer and passes on the clicks. */
#ifndef LAUNCHER_LIFE_H
#define LAUNCHER_LIFE_H

#include "town.h"

void life_step(float step);
/* Continuous wakes are sampled at a fixed rate. Clicks and splashes are immediate. */
void life_wake(float seconds);
/* Call before drawing. */
void life_ready(const Arms* arms);
void life_hills(Gfx* g);
void life_back(Gfx* g);
void life_front(Gfx* g, ArmsPaint* paint);
void life_river(Gfx* g);
void life_bank(Gfx* g);

/* Returns what is there, as ON_... */
int life_at(float x, float y);
void life_click(int what, float x, float y);
void life_free(void);

#endif
