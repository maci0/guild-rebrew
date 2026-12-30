/* Light, weather, water and sparks. */
#ifndef LAUNCHER_EFFECTS_H
#define LAUNCHER_EFFECTS_H

#include "town.h"

/* Moves everything on by `step` seconds. */
void fx_step(float step);
/* Call before drawing. */
void fx_ready(int width);
void fx_sky(Gfx* g);     /* behind the hills */
void fx_mist(Gfx* g);    /* over the town */
void fx_weather(Gfx* g); /* in front of all */
/* Mirrors the picture above the quay in the river. */
void fx_water(Gfx* g);
/* Supply stable rows above the waterline while the foreground is being drawn. */
void fx_water_from(Gfx* g, u32* const* rows);
/* Extra pixels on either side of a reflection after fx_ready. */
int fx_water_margin(void);
/* How far a wave moves the reflection sideways, `d` units below the quay. */
float water_wave(float d, float seconds);
/* Pushes the surface of the river at a point of the window. */
void fx_touch(float x, float y, float force);
void fx_splash(float x, float y);
void fx_shower(void);
/* How brightly a burst or a bolt lights the town now, 0 to 1. */
float fx_flash(void);
void fx_fireworks(const Arms* arms, float seconds);
/* A soft light added to the picture. */
void fx_glow(Gfx* g, float x, float y, float r, u32 color, float power);

/* Sparks over the charter. */
void fx_gold(float x, float y, int count, float speed);
void fx_stream(float x0, float y0, float x1, float y1, u32 color);
void fx_ember(float x, float y);
void fx_over(Gfx* g);
int fx_over_alive(void);

#endif
