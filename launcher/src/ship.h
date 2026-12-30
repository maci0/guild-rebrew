/* The cog of a merchant of the Hanse at anchor, and the pier with its crane. */
#ifndef LAUNCHER_SHIP_H
#define LAUNCHER_SHIP_H

#include "town.h"

/* Paints the ship as it lies now, for the drawing and its reflection. Call before drawing. */
void ship_ready(const Arms* arms);
void ship_draw(Gfx* g);
/* A landing below the crane, and the hoist that lowers barrels onto it. */
void pier_draw(Gfx* g);
/* Furls the sail or sets it again. Returns whether it is furled now. */
int ship_furl(void);
/* Sends the hoist to its other end. Returns 0 while it still obeys an earlier call. */
int crane_call(void);
void ship_step(float step);
void ship_free(void);

#endif
