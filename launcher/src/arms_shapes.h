/* The outlines that arms are made of. */
#ifndef LAUNCHER_ARMS_SHAPES_H
#define LAUNCHER_ARMS_SHAPES_H

#include "arms.h"

/* `r` is half the height of the charge. */
void charge_path(Gfx* g, int charge, float cx, float cy, float r);
void shield_path(Gfx* g, float x, float y, float w);
/* The half or the quarters of the field that carry the second tincture. */
void second_path(Gfx* g, int field, float x, float y, float w, float h);

/* Where the charges stand on a shield. */
typedef struct {
	float x[3];
	float y[3];
	float r;
} Places;

void place_charges(const Arms* arms, float x, float y, float w, float h, Places* p);

#endif
