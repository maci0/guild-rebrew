/* The show in the colors of the arms. */
#ifndef LAUNCHER_FIREWORKS_H
#define LAUNCHER_FIREWORKS_H

#include "town.h"

/* The light of the last burst, which fades within half a second. */
typedef struct {
	Point at;
	u32 color;
	float power;
} BurstLight;

extern BurstLight burst_light;

void fireworks_start(const Arms* arms, float seconds);
/* Lets a rocket burst. `style` is what rocket() put into it. */
void fireworks_burst(float x, float y, int style);
/* Darkens the town, clears the sky and sends the rockets. */
void fireworks_step(float step);

#endif
