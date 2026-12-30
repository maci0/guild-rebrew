/* What the hour, the weather and the fireworks do to the light of the town. */
#ifndef LAUNCHER_DAYLIGHT_H
#define LAUNCHER_DAYLIGHT_H

#include "art.h"
#include "sky.h"

/* What the pictures are lit by. */
enum {
	SET_TOWN,
	SET_DISC, /* the sun or the moon */
	SET_CLOUD,
	SET_STORM,
	SET_CARD /* and the next: one for each edition */
};

typedef struct {
	float hour;
	u32 sky[4]; /* zenith to horizon */
	u32 haze;   /* what distance fades into */
	u32 light;  /* multiplies every material */
	float night;
} Hour;

/* These two take the solar hour, in which dawn and dusk are always at the same time. */
void colors_at(Hour* out, float hour);
void light_at(ArtLight* out, float hour);

/* Puts the light of this moment into town.now and the painters of the pictures, and the look of the sky into `sky`.
 * Returns 1 if the light on a picture changed. */
int set_daylight(Sky* sky);

/* A material in the present light, seen from a distance of 0 (near) to 1. */
u32 lit(u32 base, float distance, float shade);
u32 ink(float distance);
/* The light on painted cloth. Night leaves it a little more than the walls get. */
u32 cloth_light(void);

#endif
