#include "Develop/Units/d3/d3_object.h"
#include "d3_fixed_math.h"
extern int d3_RasterLeftStepZ;
#ifdef REBREW_GOLD
#define STEP_X (d3_RasterLeftXStep)
#define STEP_Z (d3_RasterLeftStepZ)
#else
#define STEP_X d3_RasterLeftXStep
#define STEP_Z d3_RasterLeftZStep
#endif

/* ADDRESS: GOLD 0x00459e40 */
/* ADDRESS: GOLDDE 0x00459e50 */
/* ADDRESS: GOLDTL 0x00456400 */
/* ADDRESS: GOLDDETL 0x0044bbc0 */
void d3_SetupLeftEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int slope;
	int prestep;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		slope = 0x40000000 / dy;
		STEP_X = imul14(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], slope);
		STEP_Z = imul14(d3_RasterVertexZ[botIdx] - d3_RasterVertexZ[topIdx], slope);
	}
	else {
		STEP_X = idiv16(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], dy);
		STEP_Z = idiv16(d3_RasterVertexZ[botIdx] - d3_RasterVertexZ[topIdx], dy);
	}
	prestep = ((d3_RasterVertexY[topIdx] + 0xffff) & ~0xffff) - d3_RasterVertexY[topIdx];
	d3_RasterLeftX = d3_RasterVertexX[topIdx] + imul16(prestep, STEP_X);
	d3_RasterLeftZ = d3_RasterVertexZ[topIdx] + imul16(prestep, STEP_Z);
}
