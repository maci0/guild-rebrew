extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterLeftXStep;
extern int d3_RasterLeftX;

#define MUL_SHR(a, b, n) ((int) (((__int64) (a) * (b)) >> (n)))

/* ADDRESS: GOLD 0x0045a660 */
/* ADDRESS: GOLDDE 0x0045a670 */
void d3_SetupShadowLeftEdgeStep(int topIdx, int botIdx)
{
	int dy;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		d3_RasterLeftXStep = MUL_SHR(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], 0x40000000 / dy, 14);
	}
	else {
		d3_RasterLeftXStep = (int) ((__int64) (d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx]) * 0x10000 / dy);
	}
	d3_RasterLeftX =
		d3_RasterVertexX[topIdx] +
		MUL_SHR(((d3_RasterVertexY[topIdx] + 0xffff) & ~0xffff) - d3_RasterVertexY[topIdx], d3_RasterLeftXStep, 16);
}
