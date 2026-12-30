/* The unpacked pictures, shared by the code that reads them and the code that lights them. */
#ifndef LAUNCHER_ART_PLANES_H
#define LAUNCHER_ART_PLANES_H

#include "art.h"

#define SPAN 64 /* pixels that are lit in one go */

/* A stretch of a row that is all clear, all opaque or a mixture. */
enum {
	CLEAR_RUN,
	OPAQUE_RUN,
	MIXED_RUN
};

typedef struct {
	int end;
	int kind;
} AlphaRun;

typedef struct {
	ArtFrame frame;
	float zoom;
	int season;
	u8* alpha; /* all planes have the size of the frame, or are 0 */
	u8* light[ART_LIGHTS];
	u8* lamps[3];
	u8* depth;
	u8* color[3];
	int* from;      /* first and last visible column of each row */
	u32* sunlight;  /* previous pair of shade samples for each span */
	AlphaRun* runs; /* of the layers of the town */
	int runs_per_row;
	u8* lit_rows; /* 1 for each row that has been painted */
} Planes;
const Planes* art_planes(int picture);
/* Prepares the curves between the light and the screen. */
void art_curves(void);

#endif
