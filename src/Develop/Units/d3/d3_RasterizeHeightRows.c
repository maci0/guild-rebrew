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
	int lastX;
	int value;
	int row;
	int difference;
	int capValue;
	unsigned char* destination;
	int width;
	unsigned int height;
	int gridStep;
	int lastWidth;
	char* lastGrid;
	int testY;
	int remaining;
	int span;
	int growth;
	int x;
	int k;
	int rowOffset;
	unsigned int step;
	int negStride;
	int left;
	int rawLeft;
	char mark;
	char capped;
	__int64 scaled;
	int* valuePtr;

	valuePtr = &value;
	*valuePtr = 0;
	capValue = 0;
	capped = 0;
	mark = (flags & 5) != 0;
	if (mark && !(flags & 1)) {
		*valuePtr = 11;
		capValue = 11;
	}
	lastX = -1;
	row = 0;
	if (rows <= 0) {
		goto L_321;
	}
	gridStep = stride * 0x1c;
	goto L_60;
L_5d:
L_60:
	rawLeft = d3_RasterLeftX;
	left = (rawLeft + 0xffff) >> 16;
	width = ((RIGHT_X + 0xffff) >> 16) - left;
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
	difference = (int) ((unsigned int) left << 16) - rawLeft;
	destination = HEIGHTS + left;
	step = (unsigned int) HEIGHT_STEP;
	k = ROW_WIDTH;
	scaled = (__int64) difference * HEIGHT_STEP;
	height = (unsigned int) (scaled >> 16);
	height += (unsigned int) d3_RasterLeftZ;
	do {
		*destination++ = (unsigned char) (height >> 16);
		height += step;
	} while (--k != 0);
L_100:
	width = ROW_WIDTH;
	if (!mark) {
		goto L_21c;
	}
	if (RADIUS <= 0) {
		goto L_1f9;
	}
	x = left - RADIUS;
	span = ROW_WIDTH + RADIUS * 2;
	x = x <= 0 ? 0 : x;
	remaining = stride - left;
	span = span < remaining ? span : remaining;
	d3_FillVertexRecordValues(capValue, span, (int*) (GRID + x * 0x1c));
	if (capTop == 0 || capped) {
		goto L_1f4;
	}
	negStride = -stride;
	testY = row - RADIUS + startY;
	rowOffset = RADIUS * stride;
	for (k = RADIUS; k > 0; k--, testY++, rowOffset += negStride) {
		if (testY > 0) {
			growth = RADIUS - k;
			x = left - growth;
			x = x <= 0 ? 0 : x;
			span = ROW_WIDTH + growth * 2;
			span = span < remaining ? span : remaining;
			d3_FillVertexRecordValues(capValue, span, (int*) (GRID + (x - rowOffset) * 0x1c));
		}
	L_1e5:;
	}
L_1f0:
	capped = 1;
L_1f4:;
	width = ROW_WIDTH;
L_1f9:
	d3_FillVertexRecordValues(value, width, (int*) (GRID + left * 0x1c));
L_21c:
	RIGHT_X += *(int*) 0xfc2df8;
	d3_RasterLeftX += *(int*) 0xfc2de4;
	d3_RasterLeftZ += *(int*) 0xfc2dd0;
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
	negStride = -stride;
	testY = RADIUS + rows + startY;
	rowOffset = RADIUS * stride;
	for (k = RADIUS; k > 0; k--, testY--, rowOffset += negStride) {
		if (testY <= stride) {
			growth = RADIUS - k;
			x = lastX - growth;
			x = x <= 0 ? 0 : x;
			span = lastWidth + growth * 2;
			remaining = stride - lastX;
			remaining = span >= remaining ? remaining : span;
			d3_FillVertexRecordValues(capValue, remaining, (int*) (lastGrid + (x + rowOffset) * 0x1c));
		}
	L_316:;
	}
}
