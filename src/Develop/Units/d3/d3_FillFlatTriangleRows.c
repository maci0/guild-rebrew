#include <string.h>
extern int d3_RasterLeftXStep;
extern int d3_RasterRightXStep;
extern int d3_RasterRowOffset;
extern int d3_RasterLeftX;

#define LEFT_X (d3_RasterLeftX)
#define RIGHT_X (*(int*) 0xfc533c)
#define WIDTH (*(int*) 0xfe73a0)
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

	if (*(unsigned char*) 0xfb9268) {
		count = rows;
		if (count > 0) {
			do {
				left = CEIL16(d3_RasterLeftX);
				width = ADD32(CEIL16(RIGHT_X), -left);
				WIDTH = width;
				if (width > 0) {
					output8 = *(unsigned char**) 0xfc2940 + left;
					color = *(int*) 0xfe75ac;
					i = WIDTH;
					while (i > 0) {
						*output8++ = color;
						--i;
					}
				}
				d3_RasterLeftX = ADD32(d3_RasterLeftX, d3_RasterLeftXStep);
				RIGHT_X = ADD32(RIGHT_X, *(int*) 0xfc2df8);
				*(unsigned char**) &d3_RasterRowOffset += *(int*) 0x1463588;
			} while (--count);
		}
	}
	else {
		count = rows;
		if (count > 0) {
			output = *(unsigned short**) 0xfe73b0;
			do {
				left = CEIL16(d3_RasterLeftX);
				width = ADD32(CEIL16(RIGHT_X), -left);
				WIDTH = width;
				if (width > 0) {
					output += left;
					color = *(int*) 0xfe75ac;
					i = WIDTH;
					while (i > 0) {
						*output++ = color;
						--i;
					}
					output = *(unsigned short**) 0xfe73b0;
				}
				output = (*(int*) 0x14661a0) + output;
				RIGHT_X = ADD32(RIGHT_X, d3_RasterRightXStep);
				d3_RasterLeftX = ADD32(d3_RasterLeftX, d3_RasterLeftXStep);
				*(unsigned short**) 0xfe73b0 = output;
			} while (--count);
		}
	}
}
