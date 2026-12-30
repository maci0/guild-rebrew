/* Soft round lights on a picture. */
#ifndef LAUNCHER_LIGHT_H
#define LAUNCHER_LIGHT_H

#include "gfx.h"

enum {
	LIGHT_ADD, /* brightens what is there */
	LIGHT_LIFT /* only lifts pixels to the light, so that lights that overlap keep their color */
};

void light_spot(Gfx* g, float x, float y, float r, u32 color, float power, int mode);
void light_glow(Gfx* g, float x, float y, float r, u32 color, float power);

#endif
