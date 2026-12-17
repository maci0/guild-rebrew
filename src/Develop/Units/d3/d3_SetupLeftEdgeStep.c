#include "Develop/Units/d3/d3_object.h"
extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterVertexZ[];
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
/* ADDRESS: GOLDDETL 0x0044bbc0 */
void d3_SetupLeftEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int y0;
	int x0;
	int z0;
	int sx;
	int sz;
	int slope;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	y0 = d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		slope = 0x40000000 / dy;
		x0 = d3_RasterVertexX[topIdx];
		z0 = d3_RasterVertexZ[topIdx];
		sx = (d3_RasterVertexX[botIdx] - x0 * slope) >> 14;
		STEP_X = sx;
		sz = (d3_RasterVertexZ[botIdx] - z0 * slope) >> 14;
	}
	else {
		x0 = d3_RasterVertexX[topIdx];
		sx = (int) (((__int64) d3_RasterVertexX[botIdx] - x0) * 0x10000 / dy);
		z0 = d3_RasterVertexZ[topIdx];
		STEP_X = sx;
		sz = (int) (((__int64) d3_RasterVertexZ[botIdx] - z0) * 0x10000 / dy);
	}
	STEP_Z = sz;
	d3_RasterLeftX = ((((y0 + 0xffff) & ~0xffff) - y0) * sx >> 16) + x0;
	d3_RasterLeftZ = ((((y0 + 0xffff) & ~0xffff) - y0) * sz >> 16) + z0;
}
