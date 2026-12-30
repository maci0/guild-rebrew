/* Puts light, weather, water and sparks together for the scene. */
#ifndef LAUNCHER_EFFECTS_H
#define LAUNCHER_EFFECTS_H

#include "town.h"

/* Moves everything on by `step` seconds. */
void effects_step(float step);
/* Call before drawing. */
void effects_ready(int width);
void effects_sky(Gfx* g);     /* behind the hills */
void effects_mist(Gfx* g);    /* over the town */
void effects_weather(Gfx* g); /* in front of all */
/* How brightly a burst or a bolt lights the town now, 0 to 1. */
float effects_flash(void);

#endif
