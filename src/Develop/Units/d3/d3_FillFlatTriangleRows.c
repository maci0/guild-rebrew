#include <string.h>
extern int d3_RasterRightX;
extern int d3_RasterRowWidth;
extern int d3_ShadowRasterColor;
extern int dd_SurfacePitch;
extern int dd_SurfacePitchPixels;
extern unsigned char d3_ShadowRows8Bit;
extern unsigned short* d3_RasterOutput16;
extern int d3_RasterLeftXStep;
extern int d3_RasterRightXStep;
extern int d3_RasterRowOffset;
extern int d3_RasterLeftX;

#define LEFT_X (d3_RasterLeftX)
#define RIGHT_X (d3_RasterRightX)
#define WIDTH (d3_RasterRowWidth)
#define CEIL16(v) ((int) ((unsigned int) (v) + 65535U) >> 16)
#define ADD32(a, b) ((int) ((unsigned int) (a) + (unsigned int) (b)))

extern int d3_RasterLeftX;

/* Inferred: fills successive triangle spans in the selected 8/16-bit target. */
/* ADDRESS: GOLD 0x0045a730 */
/* ADDRESS: GOLDDE 0x0045a740 */
void d3_FillFlatTriangleRows(int rows)
{
	unsigned short* output;
	int left, width, i, count;
	unsigned char* output8;
	int color;

	if (d3_ShadowRows8Bit) {
		count = rows;
		if (count > 0) {
			do {
				left = CEIL16(d3_RasterLeftX);
				width = ADD32(CEIL16(RIGHT_X), -left);
				WIDTH = width;
				if (width > 0) {
					output8 = *(unsigned char**) &d3_RasterRowOffset + left;
					color = d3_ShadowRasterColor;
					i = WIDTH;
					while (i > 0) {
						*output8++ = color;
						--i;
					}
				}
				d3_RasterLeftX = ADD32(d3_RasterLeftX, d3_RasterLeftXStep);
				RIGHT_X = ADD32(RIGHT_X, d3_RasterRightXStep);
				*(unsigned char**) &d3_RasterRowOffset += dd_SurfacePitch;
			} while (--count);
		}
	}
	else {
		count = rows;
		if (count > 0) {
			output = d3_RasterOutput16;
			do {
				left = CEIL16(d3_RasterLeftX);
				width = ADD32(CEIL16(RIGHT_X), -left);
				WIDTH = width;
				if (width > 0) {
					output += left;
					color = d3_ShadowRasterColor;
					i = WIDTH;
					while (i > 0) {
						*output++ = color;
						--i;
					}
					output = d3_RasterOutput16;
				}
				output = (dd_SurfacePitchPixels) + output;
				RIGHT_X = ADD32(RIGHT_X, d3_RasterRightXStep);
				d3_RasterLeftX = ADD32(d3_RasterLeftX, d3_RasterLeftXStep);
				d3_RasterOutput16 = output;
			} while (--count);
		}
	}
}
