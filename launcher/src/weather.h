/* Fog, rain, lightning, snow, petals, leaves and fireflies. */
#ifndef LAUNCHER_WEATHER_H
#define LAUNCHER_WEATHER_H

#include "town.h"

void weather_step(float step);
/* Call before drawing. */
void weather_ready(void);
/* Drifting fog between two heights, as thick as the hour, the season and the rain make it. */
void weather_fog(Gfx* g, float from, float to);
/* Behind the clouds and in front of them. */
void weather_rainbow(Gfx* g);
void weather_lightning(Gfx* g);
/* In front of the whole town. */
void weather_draw(Gfx* g);
/* Starts a shower, or ends the present one. */
void weather_shower(void);
/* How bright the last bolt still is, 0 to 1. */
extern float bolt_light;

#endif
