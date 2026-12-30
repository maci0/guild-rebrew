/* A dragon that crosses the sky at night, or when somebody knocks at the castle. */
#ifndef LAUNCHER_DRAGON_H
#define LAUNCHER_DRAGON_H

#include "town.h"

/* It rises from the castle. */
void dragon_summon(void);
/* It breathes frost instead of fire. */
void dragon_tease(float x);
int dragon_at(float x, float y);
void dragon_draw(Gfx* g);
void dragon_step(float step);
void dragon_free(void);

#endif
