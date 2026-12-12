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
	int valueCopy;
	int leftRaw;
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
	int k;
	int difference;
	int adjustment;
	unsigned int height;
	unsigned int step;
	unsigned int carry;
	unsigned __int64 sum;
	unsigned char* destination;
	int gridStep;
	char mark;
	char capped;

	value = 0;
	valueCopy = 0;
	capped = 0;
	lastX = -1;
	mark = (flags & 5) != 0;
	if (mark && !(flags & 1)) {
		value = 11;
		valueCopy = 11;
	}
	row = 0;
	if (rows <= 0) {
		goto L_321;
	}
	gridStep = stride * 0x1c;
	goto L_60;
L_5d:
L_60:
	leftRaw = LEFT_X;
	left = ADD32(leftRaw, 0xffff) >> 16;
	width = SUB32(ADD32(RIGHT_X, 0xffff) >> 16, left);
	ROW_WIDTH = width;
	if (width <= 0) {
		goto L_21c;
	}
	lastGrid = GRID;
	lastWidth = width;
	lastX = left;
	if (!(flags & 2)) {
		goto L_100;
	}
	difference = SUB32((int) ((unsigned int) left << 16), leftRaw);
	adjustment =
		(int) (unsigned int) (((unsigned __int64) (unsigned int) difference * (unsigned int) HEIGHT_STEP) >> 16);
	height = (unsigned int) ADD32(LEFT_HEIGHT, adjustment);
	height = (height >> 16) | (height << 16);
	step = (unsigned int) HEIGHT_STEP;
	step = (step >> 16) | (step << 16);
	carry = 0;
	destination = HEIGHTS + left;
	for (k = width; k != 0; k--) {
		*destination++ = (unsigned char) height;
		sum = (unsigned __int64) height + step + carry;
		carry = (unsigned int) (sum >> 32);
		height = (unsigned int) sum;
	}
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
	x = (x <= 0) ? 0 : x;
	d3_FillVertexRecordValues(value, span, (int*) (GRID + x * 0x1c));
	if (capTop == 0 || capped) {
		goto L_1f4;
	}
	rowOffset = RADIUS * stride;
	testY = ADD32(SUB32(row, RADIUS), startY);
	for (k = RADIUS; k > 0; k--, testY++, rowOffset -= stride) {
		if (testY <= 0) {
			goto L_1e5;
		}
		growth = RADIUS - k;
		x = left - growth;
		x = (x <= 0) ? 0 : x;
		span = ROW_WIDTH + growth * 2;
		if (span >= remaining) {
			span = remaining;
		}
		d3_FillVertexRecordValues(value, span, (int*) (GRID + (x - rowOffset) * 0x1c));
	L_1e5:;
	}
L_1f0:
	capped = 1;
L_1f4:;
L_1f9:
	d3_FillVertexRecordValues(valueCopy, ROW_WIDTH, (int*) (GRID + left * 0x1c));
L_21c:
	RIGHT_X = ADD32(RIGHT_X, *(int*) 0xfc2df8);
	LEFT_HEIGHT = ADD32(LEFT_HEIGHT, *(int*) 0xfc2dd0);
	LEFT_X = ADD32(LEFT_X, *(int*) 0xfc2de4);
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
		if (testY > stride) {
			goto L_316;
		}
		growth = RADIUS - k;
		x = lastX - growth;
		x = (x <= 0) ? 0 : x;
		span = lastWidth + growth * 2;
		remaining = stride - lastX;
		if (span < remaining) {
			remaining = span;
		}
		d3_FillVertexRecordValues(value, remaining, (int*) (lastGrid + (x + rowOffset) * 0x1c));
	L_316:;
	}
}
