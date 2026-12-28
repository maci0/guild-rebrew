/* The sky of any hour: a gradient, the glow around sun or moon, thin high clouds and the band of stars. */
#ifndef LAUNCHER_SKY_H
#define LAUNCHER_SKY_H

#include "gfx.h"

typedef struct {
	u32 stops[4]; /* zenith to horizon */
	float x;      /* sun or moon, in units of the picture */
	float y;
	float glow[3];  /* light around it, 1 is full */
	float band;     /* how far the glow spreads along the horizon */
	u32 veil_high;  /* thin clouds near the zenith */
	u32 veil_low;   /* and near the horizon */
	float veil;     /* how thick they are */
	float stars;    /* 0 to 1 */
	float dim;      /* darkness over everything, 0 to 1 */
	float flash[3]; /* lightning and fireworks */
} Sky;

#define SKY_TALL 560 /* units; the town hides everything below */

/* Weaves clouds and stars. Slow, so call it once. */
void sky_open(void);
void sky_light(const Sky* sky, float zoom);
/* Paints some rows. Different rows may be painted at the same time. */
void sky_rows(Image* to, int y0, int y1);
void sky_free(void);

#endif
