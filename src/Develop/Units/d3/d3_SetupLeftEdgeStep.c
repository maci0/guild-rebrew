extern int d3_RasterLeftX;
extern int d3_RasterLeftZ;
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
extern int g_1043030[];
extern int g_1043040[];
extern int g_10425f0[];
extern int g_1042a0c;
extern int g_1042a1c;
extern int g_1042a20;
extern int g_1043290;
#define ARR_X g_1043030
#define ARR_Y g_1043040
#define ARR_Z g_10425f0
#define STEP_X g_1042a1c
#define STEP_Z g_1042a0c
#define CUR_X g_1043290
#define CUR_Z g_1042a20
#endif

/* ADDRESS: GOLD 0x00459e40 */
/* ADDRESS: GOLDTL 0x00456400 */
/* ADDRESS: GOLDDE 0x0044bbc0 */
void __cdecl d3_SetupLeftEdgeStep(int topIdx, int botIdx)
{
	int y0;
	int x0;
	int z0;
	int dy;
	int slope;
	int sx;
	int sz;
	int span;

	x0 = ARR_X[topIdx];
	y0 = ARR_Y[topIdx];

	dy = ARR_Y[botIdx] - y0;
	if (dy < 0x10000) {
		slope = 0x40000000 / dy; z0 = ARR_Z[topIdx];
		sx = (ARR_X[botIdx] - x0 * slope) >> 14;
		STEP_X = sx; sz = (ARR_Z[botIdx] - z0 * slope) >> 14;
	}
	else {
		sx = (((__int64) ARR_X[botIdx] - x0) * 0x10000 / dy);
		z0 = ARR_Z[topIdx]; STEP_X = sx; sz = (((__int64) ARR_Z[botIdx] - z0) * 0x10000 / dy);
	}

	STEP_Z = sz;
	span = ((y0 + 0xffff) & 0xffff0000) - y0;
	CUR_X = (sx * span >> 16) + x0;
	CUR_Z = (sz * span >> 16) + z0;
}
