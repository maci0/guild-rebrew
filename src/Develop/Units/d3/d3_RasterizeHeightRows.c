/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
extern int d3_RasterGridRadius;
extern int d3_RasterLeftStepZ;
extern int d3_RasterRowWidth;
/* clang-format on */

extern int d3_RasterLeftX;
extern int d3_RasterLeftZ;
#define D3_RASTER_LEFT_X d3_RasterLeftX
#define RIGHT_X (d3_RasterRightX)
#define D3_RASTER_LEFT_Z d3_RasterLeftZ
#define HEIGHT_STEP (d3_RasterSpanZStep)
#define ROW_WIDTH (d3_RasterRowWidth)
#define GRID (*(char**) &d3_RasterHeightGrid)
#define HEIGHTS (*(unsigned char**) &d3_RasterRowOffset)
#define RADIUS (d3_RasterGridRadius)
#define ADD32(a, b) ((int) ((unsigned int) (a) + (unsigned int) (b)))
#define SUB32(a, b) ((int) ((unsigned int) (a) - (unsigned int) (b)))

/* Inferred name; native scan arithmetic wraps and carries at 32 bits. */
/* ADDRESS: GOLD 0x00459fa0 */
/* ADDRESS: GOLDDE 0x00459fb0 */
void d3_RasterizeHeightRows(int rows, int stride, unsigned char flags, char capTop, int startY)
{
	char capped;
	char mark;
	int capValue;
	int row;
	unsigned char* destination;
	int testY;
	int value;
	int lastX;
	unsigned int carry;
	unsigned int height;
	int gridStep;
	int lastWidth;
	char* lastGrid;
	int left;
	int width;
	int span;
	int remaining;
	int rowOffset;
	int growth;
	int x;
	int k;
	int difference;
	unsigned int step;
	unsigned __int64 sum;

	capValue = 0;
	capped = 0;
	value = 0;
	lastX = -1;
	mark = (flags & 5) != 0;
	if (mark && !(flags & 1)) {
		value = 11;
		capValue = 11;
	}
	row = 0;
	if (rows <= 0) {
		goto L_321;
	}
	*(&gridStep) = stride * 0x1c;
	goto L_60;
L_5d:
L_60:
	difference = D3_RASTER_LEFT_X;
	left = ADD32(difference, 0xffff) >> 16;
	width = ADD32(RIGHT_X, 0xffff) >> 16;
	width -= left;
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
	difference = SUB32((int) ((unsigned int) left << 16), difference);
	sum = (unsigned __int64) ((__int64) difference * HEIGHT_STEP);
	difference = (int) ((__int64) sum >> 16);
	destination = HEIGHTS + left;
	step = (unsigned int) HEIGHT_STEP;
	k = ROW_WIDTH;
	height = (unsigned int) D3_RASTER_LEFT_Z + (unsigned int) difference;
	height = (height >> 16) | (height << 16);
	step = (step >> 16) | (step << 16);
	do {
		*destination++ = (unsigned char) height;
		height += step;
	} while (--k != 0);
L_100:
	if (!mark) {
		goto L_21c;
	}
	if (RADIUS <= 0) {
		goto L_1f9;
	}
	span = ADD32(ROW_WIDTH, RADIUS * 2);
	x = SUB32(left, RADIUS);
	x = x <= 0 ? 0 : x;
	remaining = SUB32(stride, left);
	if (span >= remaining) {
		span = remaining;
	}
	d3_FillVertexRecordValues(capValue, span, (int*) (GRID + x * 0x1c));
	if (capTop == 0 || capped) {
		goto L_1f4;
	}
	rowOffset = RADIUS * stride;
	testY = ADD32(SUB32(row, RADIUS), startY);
	carry = (unsigned int) -stride;
	k = RADIUS;
	while (k > 0) {
		if (testY > 0) {
			growth = RADIUS - k;
			x = left - growth;
			if (x <= 0) {
				x = 0;
			}
			span = ROW_WIDTH + growth * 2;
			if (span >= remaining) {
				span = remaining;
			}
			d3_FillVertexRecordValues(capValue, span, (int*) (GRID + (x - rowOffset) * 0x1c));
		}
		k--;
		testY++;
		rowOffset += (int) carry;
	}
L_1f0:
	capped = 1;
L_1f4:;
L_1f9:
	d3_FillVertexRecordValues(value, ROW_WIDTH, (int*) (GRID + left * 0x1c));
L_21c:
	RIGHT_X = ADD32(RIGHT_X, d3_RasterRightXStep);
	D3_RASTER_LEFT_X = ADD32(D3_RASTER_LEFT_X, d3_RasterLeftXStep);
	D3_RASTER_LEFT_Z = ADD32(D3_RASTER_LEFT_Z, d3_RasterLeftStepZ);
	HEIGHTS += stride;
	GRID += *(&gridStep);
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
	carry = (unsigned int) -stride;
	for (k = RADIUS; k > 0; k--) {
		if (testY <= stride) {
			growth = RADIUS - k;
			x = lastX - growth;
			x = x <= 0 ? 0 : x;
			span = lastWidth + growth * 2;
			remaining = span < stride - lastX ? span : stride - lastX;
			d3_FillVertexRecordValues(capValue, remaining, (int*) (lastGrid + (x + rowOffset) * 0x1c));
		}
		testY--;
		rowOffset += (int) carry;
	}
}
