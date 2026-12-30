/* What the waves on the river do to its reflection. Between two steps of the waves nothing here changes, so several
 * threads can draw from it. */
#ifndef LAUNCHER_RIPPLES_H
#define LAUNCHER_RIPPLES_H

#include "town.h"

/* Cells of the surface: 3 units wide and 1 unit deep, so round waves look flat. */
#define POOL_W 402
#define POOL_H 158
#define WIDEST 4096 /* pixels of a row that have a cell of their own */

/* Signed shorts cover the full window and the light range even before the final clamps. */
typedef struct {
	short offset; /* pixels that the reflection moves sideways */
	short light;
} Ripple;

typedef struct {
	int stirred;
	int left; /* the pixels that ripple in a stirred row */
	int right;
} RippleRow;

extern Ripple ripple[POOL_H][POOL_W];
extern RippleRow ripple_row[POOL_H];
extern u16 ripple_cell[WIDEST];     /* the column of the pool for each pixel */
extern int ripple_cell_end[POOL_W]; /* the first pixel past each visible column */

/* Call before drawing a picture of this width. */
void ripples_ready(int width);
/* The most that any ripple moves the reflection, in pixels. */
int ripples_reach(void);

#endif
