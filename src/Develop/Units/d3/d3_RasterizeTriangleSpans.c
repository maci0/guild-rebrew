extern int g_1040620;
extern int g_1040624;
extern int g_1042580;
extern int g_1042a0c;
extern int g_1042a1c;
extern int g_1042a20;
extern int g_1042a2c;
extern int g_1043290;
extern int g_1043298;
extern int g_10529c0;
extern int g_10529cc;
void d3_RasterizeFlatHeightSpan(int, int, int, int, int, int, int, int, int, int);
void d3_FillDiamondAreaIfHeight(int, int, int, int, int, int, int, int, int, int);
void d3_RasterizeHeightSpanAndMarkGrid(int, int, int, int, int, int, int, int, int, int);
/* ADDRESS: GOLDTL 0x00455d30 */
/* ADDRESS: GOLDDETL 0x0044b4f0 */
void d3_RasterizeTriangleSpans(int count, int stride, unsigned char flags, int unused, int startY)
{
	void (*cb)(int, int, int, int, int, int, int, int, int, int);
	int mode;
	int leftInt;
	int i;
	unsigned char hasHeight;

	i = 0;
	mode = 0;
	hasHeight = (flags & 5) != 0;
	if (hasHeight && (flags & 1) == 0) {
		mode = 11;
	}
	if (hasHeight) {
		if (flags & 2) {
			cb = d3_RasterizeHeightSpanAndMarkGrid;
		}
		else {
			cb = d3_FillDiamondAreaIfHeight;
		}
	}
	else {
		cb = d3_RasterizeFlatHeightSpan;
	}
	if (count <= 0) {
		return;
	}
	do {
		leftInt = (g_1043290 + 0xffff) >> 16;
		g_10529c0 = ((g_1043298 + 0xffff) >> 16) - leftInt;
		if (g_10529c0 > 0) {
			cb((((leftInt << 16) - g_1043290) * g_10529cc >> 16) + g_1042a20,
			   g_10529cc,
			   mode,
			   g_10529c0,
			   g_1042580 + leftInt,
			   g_1040624,
			   leftInt,
			   i + startY,
			   stride,
			   g_1040620);
		}
		g_1043290 = g_1043290 + g_1042a1c;
		g_1043298 = g_1043298 + g_1042a2c;
		g_1042a20 = g_1042a20 + g_1042a0c;
		g_1042580 = g_1042580 + stride;
		i++;
	} while (i < count);
}
