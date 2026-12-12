#include "Develop/Units/d3/d3_object.h"

#define LEFT_X (*(int*)0xfc5334)
#define RIGHT_X (*(int*)0xfc533c)
#define LEFT_HEIGHT (*(int*)0xfc2de8)
#define HEIGHT_STEP (*(int*)0xfe73b8)
#define ROW_WIDTH (*(int*)0xfe73a0)
#define GRID (*(char**)0xfb9270)
#define HEIGHTS (*(unsigned char**)0xfc2940)
#define RADIUS (*(int*)0xfb926c)
#define ADD32(a,b) ((int)((unsigned int)(a) + (unsigned int)(b)))
#define SUB32(a,b) ((int)((unsigned int)(a) - (unsigned int)(b)))

/* Inferred name; native scan arithmetic wraps and carries at 32 bits. */
/* ADDRESS: GOLD 0x00459fa0 */
void d3_RasterizeHeightRows(int rows, int stride, unsigned char flags, char capTop, int startY)
{
	int value;
	int value2;
	int row;
	int left;
	int width;
	int lastX;
	int lastWidth;
	char* lastGrid;
	int span;
	int remaining;
	int rowOffset;
	int testY;
	int growth;
	int x;
	int difference;
	int adjustment;
	unsigned int height;
	unsigned int step;
	unsigned int carry;
	__int64 product;
	unsigned char* destination;
	int gridStep;
	char mark;
	char capped;

	value = 0;
	value2 = 0;
	capped = 0;
	lastX = -1;
	mark = (flags & 5) != 0;
	if (mark) {
		if (!(flags & 1)) {
			value = 11;
			value2 = 11;
		}
	}
	row = 0;
	if (rows > 0) {
		gridStep = stride * 0x1c;
		goto L_60;
	}
	goto L_321;
L_5d:
	flags = flags;
L_60:
	left = ADD32(LEFT_X, 0xffff) >> 16;
	width = SUB32(ADD32(RIGHT_X, 0xffff) >> 16, left);
	ROW_WIDTH = width;
	if (width > 0) {
		lastGrid = GRID;
		lastWidth = width;
		lastX = left;
		if (flags & 2) {
			difference = SUB32((int) ((unsigned int) left << 16), LEFT_X);
			product = (__int64) difference * HEIGHT_STEP;
			adjustment = *(int*) ((char*) &product + 2);
			height = (unsigned int) ADD32(LEFT_HEIGHT, adjustment);
			height = (height >> 16) | (height << 16);
			step = (unsigned int) HEIGHT_STEP;
			step = (step >> 16) | (step << 16);
			carry = 0;
			destination = HEIGHTS + left;
			do {
				*destination++ = (unsigned char) height;
				carry = (height + step + carry < height) ? 1 : 0;
				height = height + step + carry;
			} while (--width != 0);
		}
		if (mark) {
			if (RADIUS > 0) {
				span = ADD32(ROW_WIDTH, RADIUS * 2);
				remaining = SUB32(stride, left);
				if (!(span < remaining)) {
					span = remaining;
				}
				x = left - RADIUS;
				x = x & ((x > 0) ? -1 : 0);
				d3_FillVertexRecordValues(value, span, (int*) (GRID + x * 0x1c));
				if (capTop != 0) {
					if (!capped) {
						rowOffset = RADIUS * stride;
						testY = ADD32(SUB32(row, RADIUS), startY);
						growth = RADIUS;
						if (growth > 0) {
							do {
								if (testY > 0) {
									x = left - (RADIUS - growth);
									x = x & ((x > 0) ? -1 : 0);
									span = ROW_WIDTH + (RADIUS - growth) * 2;
									if (!(span < remaining)) {
										span = remaining;
									}
									d3_FillVertexRecordValues(value, span, (int*) (GRID + (x - rowOffset) * 0x1c));
								}
								growth--;
								testY++;
								rowOffset -= stride;
							} while (growth > 0);
						}
						capped = 1;
					}
				}
			}
			d3_FillVertexRecordValues(value2, ROW_WIDTH, (int*) (GRID + left * 0x1c));
		}
	}
	RIGHT_X = ADD32(RIGHT_X, *(int*) 0xfc2df8);
	LEFT_X = ADD32(LEFT_X, *(int*) 0xfc2de4);
	LEFT_HEIGHT = ADD32(LEFT_HEIGHT, *(int*) 0xfc2dd0);
	HEIGHTS += stride;
	GRID += gridStep;
	row++;
	if (row < rows) {
		goto L_5d;
	}
L_321:
	if (lastX < 0) {
		return;
	}
	if (!mark) {
		return;
	}
	if (RADIUS <= 0) {
		return;
	}
	testY = RADIUS + rows + startY;
	rowOffset = RADIUS * stride;
	growth = RADIUS;
	if (growth > 0) {
		do {
			if (!(testY > stride)) {
				x = lastX - (RADIUS - growth);
				x = x & ((x > 0) ? -1 : 0);
				span = lastWidth + (RADIUS - growth) * 2;
				remaining = stride - lastX;
				if (span < remaining) {
					remaining = span;
				}
				d3_FillVertexRecordValues(value, remaining, (int*) (lastGrid + (x + rowOffset) * 0x1c));
			}
			growth--;
			testY--;
			rowOffset -= stride;
		} while (growth > 0);
	}
}
