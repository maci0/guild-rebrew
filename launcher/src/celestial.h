/* What shines and drifts in the sky: the sun or the moon, stars and clouds. */
#ifndef LAUNCHER_CELESTIAL_H
#define LAUNCHER_CELESTIAL_H

#include "town.h"

void celestial_step(float step);
/* Call before drawing. */
void celestial_ready(void);
/* The stars and the beams of the sun, which lie behind the rainbow. */
void celestial_twinkle(Gfx* g);
void celestial_rays(Gfx* g);
void celestial_lamp(Gfx* g);
void celestial_shooting_star(Gfx* g);
void celestial_clouds(Gfx* g);

#endif
