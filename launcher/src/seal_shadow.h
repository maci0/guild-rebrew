/* The shadow that the seal throws on the parchment. */
#ifndef LAUNCHER_SEAL_SHADOW_H
#define LAUNCHER_SEAL_SHADOW_H

#include "gfx.h"

typedef struct {
	int left, right;
} Span;

/* The picture of the seal in pixels of the target. Its opaque middle hides the shadow. */
typedef struct {
	int left;
	int top;
	int rows;
	const Span* solid; /* of each row, from `left` */
} Wax;

/* Draws the shadow of a seal pressed down as far as `press` around x, y. */
void seal_shadow(Gfx* g, float x, float y, float press, float zoom, const Wax* wax);
void seal_shadow_free(void);

#endif
