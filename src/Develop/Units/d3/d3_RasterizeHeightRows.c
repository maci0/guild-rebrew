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
	char* lastGrid;
	int lastWidth;
	int gridStep;
	int span;
	int widthCopy;
	unsigned char* destination;
	int value2;
	int tmp;
	int row;
	int value;
	int lastX;
	int left;
	int width;
	int remaining;
	int rowOffset;
	int testY;
	int growth;
	int x;
	int k;
	int difference;
	int adjustment;
	unsigned int height;
	unsigned int step;
	unsigned int carry;
	unsigned __int64 sum;
	char mark;
	char capped;
	unsigned char flagCopy;
	value = 0;
	value2 = 0;
	capped = 0;
	mark = (flags & 5) != 0;
	if (mark && !(flags & 1)) {
		value = 11;
		value2 = 11;
	}
	row = 0;
	lastX = -1;
	if (rows <= 0) {
		goto L_321;
	}
	gridStep = stride * 0x1c;
	flagCopy = flags;
	goto L_60;
L_5d:
	flagCopy = flags;
L_60:
	left = ADD32(LEFT_X, 0xffff) >> 16;
	width = SUB32(ADD32(RIGHT_X, 0xffff) >> 16, left);
	ROW_WIDTH = width;
	if (width <= 0) {
		goto L_21c;
	}
	lastGrid = GRID;
	lastWidth = width;
	lastX = left;
	if (!(flagCopy & 2)) {
		goto L_100;
	}
	difference = SUB32((int) ((unsigned int) left << 16), LEFT_X);
	adjustment = (int) (((__int64) difference * HEIGHT_STEP) >> 16);
	height = (unsigned int) ADD32(LEFT_HEIGHT, adjustment);
	height = (height >> 16) | (height << 16);
	step = (unsigned int) HEIGHT_STEP;
	step = (step >> 16) | (step << 16);
	carry = 0;
	destination = HEIGHTS + left;
	widthCopy = width;
	do {
		*destination++ = (unsigned char) height;
		sum = (unsigned __int64) height + step + carry;
		carry = (unsigned int) (sum >> 32);
		height = (unsigned int) sum;
	} while (--widthCopy != 0);
L_100:
	if (!mark) {
		goto L_21c;
	}
	if (RADIUS <= 0) {
		goto L_1f9;
	}
	span = ADD32(ROW_WIDTH, RADIUS * 2);
	remaining = SUB32(stride, left);
	if (span >= remaining) {
		span = remaining;
	}
	x = SUB32(left, RADIUS);
	if (x < 1) {
		x = 0;
	}
	d3_FillVertexRecordValues(value, span, (int*) (GRID + x * 0x1c));
	if (capTop == 0 || capped) {
		goto L_1f4;
	}
	rowOffset = RADIUS * stride;
	testY = ADD32(SUB32(row, RADIUS), startY);
	for (k = RADIUS; k > 0; k--, testY++, rowOffset -= stride) {
		if (testY > 0) {
			growth = RADIUS - k;
			x = left - growth;
			if (x < 1) {
				x = 0;
			}
			span = ROW_WIDTH + growth * 2;
			if (span >= remaining) {
				span = remaining;
			}
			d3_FillVertexRecordValues(value, span, (int*) (GRID + (x - rowOffset) * 0x1c));
		}
	}
	capped = 1;
L_1f4:
L_1f9:
	d3_FillVertexRecordValues(value2, ROW_WIDTH, (int*) (GRID + left * 0x1c));
L_21c:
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
	for (k = RADIUS; k > 0; k--, testY--, rowOffset -= stride) {
		if (testY <= stride) {
			growth = RADIUS - k;
			x = lastX - growth;
			if (x < 1) {
				x = 0;
			}
			span = lastWidth + growth * 2;
			remaining = stride - lastX;
			if (span >= remaining) {
				span = remaining;
			}
			d3_FillVertexRecordValues(value, span, (int*) (lastGrid + (x + rowOffset) * 0x1c));
		}
	}
}
