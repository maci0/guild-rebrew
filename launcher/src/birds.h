/* Birds in the sky and the doves of the church. */
#ifndef LAUNCHER_BIRDS_H
#define LAUNCHER_BIRDS_H

#include "town.h"

void birds_draw(Gfx* g);
void doves_draw(Gfx* g);
/* A flock leaves the church tower, and its bells ring. */
void doves_release(void);
void birds_step(float step);

#endif
