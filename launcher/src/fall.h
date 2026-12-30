/* The fall from the stars to the town at the start. */
#ifndef LAUNCHER_FALL_H
#define LAUNCHER_FALL_H

#include "town.h"

/* Paints the stars. Close them once the town is reached. */
int fall_open(void);
/* Places the town `dy` pixels down and moves the clouds by the unrounded distance in scene units. */
void fall_paint(Image* frame, const Image* stage, float down, int dy);
void fall_close(void);

#endif
