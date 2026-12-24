#include "d3_fixed_math.h"

extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterLeftXStep;
extern int d3_RasterLeftX;

/* ADDRESS: GOLD 0x0045a660 */
/* ADDRESS: GOLDDE 0x0045a670 */
void d3_SetupShadowLeftEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int prestep;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		dy = 0x40000000 / dy;
		d3_RasterLeftXStep = imul14(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], dy);
	}
	else {
		d3_RasterLeftXStep = idiv16(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], dy);
	}
	prestep = ((d3_RasterVertexY[topIdx] + 0xffff) & ~0xffff) - d3_RasterVertexY[topIdx];
	d3_RasterLeftX = d3_RasterVertexX[topIdx] + imul16(prestep, d3_RasterLeftXStep);
}
