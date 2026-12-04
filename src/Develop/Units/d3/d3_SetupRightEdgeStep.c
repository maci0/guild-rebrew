

extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterRightXStep;
extern int d3_RasterRightX;

/* ADDRESS: GOLDDE 0x0044b450 */
void __cdecl d3_SetupRightEdgeStep(int topIdx, int botIdx)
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
	} else {
		slope = (((__int64) d3_RasterVertexX[botIdx] - x0) * 0x10000 / dy);
	}
	d3_RasterRightXStep = slope;
	d3_RasterRightX = ((((y0 + 0xffff) & ~0xffff) - y0) * slope >> 16) + x0;
}
