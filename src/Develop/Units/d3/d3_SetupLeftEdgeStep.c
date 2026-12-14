#include "Develop/Units/d3/d3_object.h"
extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterVertexZ[];
#define ARR_X d3_RasterVertexX
#define ARR_Y d3_RasterVertexY
#define ARR_Z d3_RasterVertexZ
#define CUR_X d3_RasterLeftX
#define CUR_Z d3_RasterLeftZ
#ifdef REBREW_GOLD
#define STEP_X (*(int*) 0xfc2de4)
#define STEP_Z (*(int*) 0xfc2dd0)
#else
extern int d3_RasterLeftZStep;
extern int d3_RasterLeftXStep;
#define STEP_X d3_RasterLeftXStep
#define STEP_Z d3_RasterLeftZStep
#endif

/* ADDRESS: GOLD 0x00459e40 */
/* ADDRESS: GOLDTL 0x00456400 */
/* ADDRESS: GOLDDE 0x0044bbc0 */
void d3_SetupLeftEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int sx;
	int sz;
	int x0;
	int z0;
	int y0;
	int slope;
	int span;

	dy = ARR_Y[botIdx] - ARR_Y[topIdx];
	y0 = ARR_Y[topIdx];
	x0 = ARR_X[topIdx];

	if (dy < 0x10000) {
		z0 = ARR_Z[topIdx];
		slope = 0x40000000 / dy;
		sx = ARR_X[botIdx] - x0 * slope;
		sz = ARR_Z[botIdx] - z0 * slope;
		sx >>= 14;
		STEP_X = sx;
		sz >>= 14;
	}
	else {
		sx = (int) (((__int64) ARR_X[botIdx] - x0) * 0x10000 / dy);
		z0 = ARR_Z[topIdx];
		STEP_X = sx;
		sz = (int) (((__int64) ARR_Z[botIdx] - z0) * 0x10000 / dy);
	}

	STEP_Z = sz;
	span = ((y0 + 0xffff) & 0xffff0000) - y0;
	sx = x0 + ((sx * span) >> 16);
	CUR_X = sx;
	sz = z0 + ((sz * span) >> 16);
	CUR_Z = sz;
}
