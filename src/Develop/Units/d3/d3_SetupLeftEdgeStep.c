#include "Develop/Units/d3/d3_object.h"
#ifdef REBREW_GOLD
#define ARR_X ((int*) 0xfc50d0)
#define ARR_Y ((int*) 0xfc50e0)
#define ARR_Z ((int*) 0xfc29b0)
#define STEP_X (*(int*) 0xfc2de4)
#define STEP_Z (*(int*) 0xfc2dd0)
#define CUR_X (*(int*) 0xfc5334)
#define CUR_Z (*(int*) 0xfc2de8)
#elif defined(REBREW_GOLDDE)
#define ARR_X ((int*) 0xfe7f30)
#define ARR_Y ((int*) 0xfe7f40)
#define ARR_Z ((int*) 0xfe78f0)
#define STEP_X (*(int*) 0xfe791c)
#define STEP_Z (*(int*) 0xfe790c)
#define CUR_X d3_RasterLeftX
#define CUR_Z d3_RasterLeftZ
#else
extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterVertexZ[];
extern int d3_RasterLeftZStep;
extern int d3_RasterLeftXStep;
#define ARR_X d3_RasterVertexX
#define ARR_Y d3_RasterVertexY
#define ARR_Z d3_RasterVertexZ
#define STEP_X d3_RasterLeftXStep
#define STEP_Z d3_RasterLeftZStep
#define CUR_X d3_RasterLeftX
#define CUR_Z d3_RasterLeftZ
#endif

/* ADDRESS: GOLD 0x00459e40 */
/* ADDRESS: GOLDTL 0x00456400 */
/* ADDRESS: GOLDDE 0x0044bbc0 */
void d3_SetupLeftEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int y0;
	int x0;
	int z0;
	int slope;
	int sx;
	int sz;
	int span;
	__int64 t;

	dy = ARR_Y[botIdx] - ARR_Y[topIdx];
	y0 = ARR_Y[topIdx];
	x0 = ARR_X[topIdx];

	if (dy < 0x10000) {
		z0 = ARR_Z[topIdx];
		slope = 0x40000000 / dy;
		sx = ARR_X[botIdx];
		sx -= x0 * slope;
		sx >>= 14;
		sz = ARR_Z[botIdx];
		sz -= z0 * slope;
		STEP_X = sx;
		sz >>= 14;
	}
	else {
		sx = (((__int64) ARR_X[botIdx] - x0) * 0x10000 / dy);
		z0 = ARR_Z[topIdx];
		t = (__int64) ARR_Z[botIdx] - z0;
		STEP_X = sx;
		sz = (int) (t * 0x10000 / dy);
	}

	STEP_Z = sz;
	span = ((y0 + 0xffff) & 0xffff0000) - y0;
	CUR_X = x0 + ((sx * span) >> 16);
	CUR_Z = z0 + ((sz * span) >> 16);
}
