#include <string.h>

#define LEFT_X (*(int*)0xfc5334)
#define RIGHT_X (*(int*)0xfc533c)
#define WIDTH (*(int*)0xfe73a0)
#define CEIL16(v) ((int)((unsigned int)(v)+65535U)>>16)
#define ADD32(a,b) ((int)((unsigned int)(a)+(unsigned int)(b)))

/* Inferred: fills successive triangle spans in the selected 8/16-bit target. */
/* ADDRESS: GOLD 0x0045a730 */
void d3_FillFlatTriangleRows(int rows)
{
	int left, width, i;
	unsigned short* output;
	unsigned short color;

	if (*(unsigned char*) 0xfb9268) {
		while (rows > 0) {
			left = CEIL16(LEFT_X);
			width = ADD32(CEIL16(RIGHT_X), -left);
			WIDTH = width;
			if (width > 0) {
				output = *(unsigned short**) 0xfc2940 + left;
				color = *(unsigned short*) 0xfe75ac;
				for (i = 0; i < width; ++i) {
					output[i] = color;
				}
			}
			LEFT_X = ADD32(LEFT_X, *(int*) 0xfc2de4);
			RIGHT_X = ADD32(RIGHT_X, *(int*) 0xfc2df8);
			*(unsigned short**) 0xfe73b0 += *(int*) 0x14661a0;
			--rows;
		}
	}
	else {
		while (rows >= 1) {
			left = CEIL16(LEFT_X);
			width = ADD32(CEIL16(RIGHT_X), -left);
			WIDTH = width;
			if (0 < width) {
				output = *(unsigned short**) 0xfc2940 + left;
				color = *(unsigned short*) 0xfe75ac;
				i = 0;
				if (i < width) {
					do {
						output[i] = color;
						++i;
					} while (i < width);
				}
			}
			LEFT_X = ADD32(LEFT_X, *(int*) 0xfc2de4);
			RIGHT_X = ADD32(RIGHT_X, *(int*) 0xfc2df8);
			*(unsigned short**) 0xfe73b0 += *(int*) 0x14661a0;
			--rows;
		}
	}
}
