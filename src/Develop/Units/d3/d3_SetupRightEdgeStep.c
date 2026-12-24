#include "d3_fixed_math.h"

extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterRightXStep;
extern int d3_RasterRightX;

/* ADDRESS: GOLD 0x00459d70 */
/* ADDRESS: GOLDDE 0x00459d80 */
/* ADDRESS: GOLDDETL 0x0044b450 */
void d3_SetupRightEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int prestep;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		dy = 0x40000000 / dy;
		d3_RasterRightXStep = imul14(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], dy);
	}
	else {
		d3_RasterRightXStep = idiv16(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], dy);
	}
	prestep = ((d3_RasterVertexY[topIdx] + 0xffff) & ~0xffff) - d3_RasterVertexY[topIdx];
	d3_RasterRightX = d3_RasterVertexX[topIdx] + imul16(prestep, d3_RasterRightXStep);
}
