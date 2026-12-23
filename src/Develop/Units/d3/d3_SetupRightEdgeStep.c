extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterRightXStep;
extern int d3_RasterRightX;

#ifdef REBREW_GOLD
#define MUL_SHR(a, b, n) ((int) (((__int64) (a) * (b)) >> (n)))

/* ADDRESS: GOLD 0x00459d70 */
/* ADDRESS: GOLDDE 0x00459d80 */
void d3_SetupRightEdgeStep(int topIdx, int botIdx)
{
	int dy;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		d3_RasterRightXStep = MUL_SHR(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], 0x40000000 / dy, 14);
		dy = ((d3_RasterVertexY[topIdx] + 0xffff) & ~0xffff) - d3_RasterVertexY[topIdx];
	}
	else {
		d3_RasterRightXStep = (int) ((__int64) (d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx]) * 0x10000 / dy);
		dy = ((d3_RasterVertexY[topIdx] + 0xffff) & ~0xffff) - d3_RasterVertexY[topIdx];
	}
	d3_RasterRightX = d3_RasterVertexX[topIdx] + MUL_SHR(dy, d3_RasterRightXStep, 16);
}
#else
/* ADDRESS: GOLDDETL 0x0044b450 */
void d3_SetupRightEdgeStep(int topIdx, int botIdx)
{
	int y0;
	int dy;
	int x0;
	int slope;

	y0 = d3_RasterVertexY[topIdx];
	dy = d3_RasterVertexY[botIdx] - y0;
	x0 = d3_RasterVertexX[topIdx];
	if (dy < 0x10000) {
		slope = (d3_RasterVertexX[botIdx] - x0 * (0x40000000 / dy)) >> 14;
	}
	else {
		slope = (((__int64) d3_RasterVertexX[botIdx] - x0) * 0x10000 / dy);
	}
	d3_RasterRightXStep = slope;
	d3_RasterRightX = ((((y0 + 0xffff) & ~0xffff) - y0) * slope >> 16) + x0;
}
#endif
