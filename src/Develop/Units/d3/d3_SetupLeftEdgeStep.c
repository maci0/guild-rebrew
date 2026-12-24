#include "Develop/Units/d3/d3_object.h"
extern int d3_RasterLeftStepZ;
#ifdef REBREW_GOLD
#define STEP_X (d3_RasterLeftXStep)
#define STEP_Z (d3_RasterLeftStepZ)
#else
#define STEP_X d3_RasterLeftXStep
#define STEP_Z d3_RasterLeftZStep
#endif

#ifdef REBREW_GOLD
#define MUL_SHR(a, b, n) ((int) (((__int64) (a) * (b)) >> (n)))

/* ADDRESS: GOLD 0x00459e40 */
/* ADDRESS: GOLDDE 0x00459e50 */
void d3_SetupLeftEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int slope;
	int prestep;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		slope = 0x40000000 / dy;
		STEP_X = MUL_SHR(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], slope, 14);
		STEP_Z = MUL_SHR(d3_RasterVertexZ[botIdx] - d3_RasterVertexZ[topIdx], slope, 14);
	}
	else {
		STEP_X = (int) ((__int64) (d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx]) * 0x10000 / dy);
		STEP_Z = (int) ((__int64) (d3_RasterVertexZ[botIdx] - d3_RasterVertexZ[topIdx]) * 0x10000 / dy);
	}
	prestep = ((d3_RasterVertexY[topIdx] + 0xffff) & ~0xffff) - d3_RasterVertexY[topIdx];
	d3_RasterLeftX = d3_RasterVertexX[topIdx] + MUL_SHR(prestep, STEP_X, 16);
	d3_RasterLeftZ = d3_RasterVertexZ[topIdx] + MUL_SHR(prestep, STEP_Z, 16);
}
#else
/* ADDRESS: GOLDTL 0x00456400 */
/* ADDRESS: GOLDDETL 0x0044bbc0 */
void d3_SetupLeftEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int z0;
	int y0;
	int x0;
	int sx;
	int sz;
	int slope;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		slope = 0x40000000 / dy;
		x0 = d3_RasterVertexX[topIdx];
		z0 = d3_RasterVertexZ[topIdx];
		sx = (d3_RasterVertexX[botIdx] - x0 * slope) >> 14;
		STEP_X = sx;
		sz = (d3_RasterVertexZ[botIdx] - z0 * slope) >> 14;
		y0 = d3_RasterVertexY[topIdx];
	}
	else {
		y0 = d3_RasterVertexY[topIdx];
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
#endif
