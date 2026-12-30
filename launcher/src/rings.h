/* Rings of light that spread on the river after a click. */
#ifndef LAUNCHER_RINGS_H
#define LAUNCHER_RINGS_H

#include "town.h"

void rings_add(float x, float y);
void rings_step(float step);
/* Over the reflection, behind the boats and birds. */
void rings_draw(Gfx* g);

#endif
