/* What moves on the houses: sails, bells, washing, smoke, flags and a cat. */
#ifndef LAUNCHER_STREET_H
#define LAUNCHER_STREET_H

#include "town.h"

/* In the coordinates of the layer they stand on. */
void mill_draw(Gfx* g);
void bells_draw(Gfx* g);
void clock_draw(Gfx* g);
void smoke_draw(Gfx* g, int layer);
void cat_draw(Gfx* g);
void laundry_draw(Gfx* g);
/* The long banner on the gate tower bears the arms. */
void banner_draw(Gfx* g, ArmsPaint* paint);
/* Gilded crosses and vanes catch the sun by turns. */
void glints_draw(Gfx* g);
void lanterns_draw(Gfx* g);
void coins_draw(Gfx* g);

int cat_at(float x, float y);
/* Returns -1 where no chimney is. */
int chimney_at(float x, float y);

/* What a click sets off. */
void cat_leap(void);
void chimney_heart(int chimney);
void clock_spin(void);
void gate_spill(void);
void mill_gust(void);

void street_step(float step);

#endif
