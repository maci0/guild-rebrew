#include "Develop/Units/d3/d3_object.h"
extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterVertexZ[];
extern int d3_RasterSpanZStep;
extern int d3_RasterRowOffset;
extern int d3_RasterHeightGrid;

#include "Develop/Units/d3/d3_triangle_neighbors.h"


/* ADDRESS: GOLDTL 0x00456080 */
/* ADDRESS: GOLDDE 0x0044b840 */
void d3_RasterizeHeightTriangle(
	float* v,
	unsigned char* colors,
	int base,
	int size,
	unsigned char flags,
	int grid,
	int r
)
{
	volatile int top;
	int ymin = size << 16;
	int i = 0;
	int upper1;
	int lower1;
	int lower2;
	int upper2;
	int flip;
	int y1;
	int y2;
	int count;
	float det;
	float dy1;
	float dy2;

	top = -1;
	det = v[3] * v[4] - v[2] * v[5] + v[2] * v[1] - v[0] * v[3] + v[0] * v[5] - v[4] * v[1];
	if (det > 0.0) {
		do {
			d3_RasterVertexX[i] = (v[4 - 2 * i] * 65536.0f);
			d3_RasterVertexY[i] = (v[5 - 2 * i] * 65536.0f);
			d3_RasterVertexZ[i] = colors[2 - i] << 16;
			if (d3_RasterVertexY[i] <= ymin) {
				ymin = d3_RasterVertexY[i];
				top = i;
			}
			i++;
		} while (i < 3);
	}
	else {
		do {
			d3_RasterVertexX[i] = (v[2 * i] * 65536.0f);
			d3_RasterVertexY[i] = (v[2 * i + 1] * 65536.0f);
			d3_RasterVertexZ[i] = colors[i] << 16;
			if (d3_RasterVertexY[i] <= ymin) {
				ymin = d3_RasterVertexY[i];
				top = i;
			}
			i++;
		} while (i < 3);
	}
	flip = top;
	if (flip == -1) {
		return;
	}
	if (grid == 0) {
		flags &= 2;
	}
	if (base == 0) {
		flags &= 5;
	}
	if (flags == 0) {
		return;
	}
	lower2 = d3_TriangleVertexNeighbors[flip].next;
	if (d3_RasterVertexY[lower2] == ymin) {
		lower1 = d3_TriangleVertexNeighbors[flip].previous;
		upper2 = lower2;
		lower2 = d3_TriangleVertexNeighbors[lower2].next;
		upper1 = flip;
	}
	else {
		upper1 = d3_TriangleVertexNeighbors[flip].previous;
		if (d3_RasterVertexY[upper1] == ymin) {
			lower1 = d3_TriangleVertexNeighbors[upper1].previous;
			upper2 = flip;
		}
		else {
			lower1 = upper1;
			upper1 = top;
			upper2 = upper1;
		}
	}
	dy1 = v[5] - v[3];
	dy2 = v[1] - v[3];
	det = (v[0] - v[2]) * dy1 - (v[4] - v[2]) * dy2;
	if (det == 0.0f) {
		d3_RasterSpanZStep = 0;
	}
	else {
		count = colors[1];
		det = ((colors[0] - count) * dy1 - (colors[2] - count) * dy2) * (65536.0f / det);
		*(volatile float*) &det = det;
		d3_RasterSpanZStep = (int) det;
	}
	if (d3_RasterVertexY[lower1] - d3_RasterVertexY[upper1] <= 0) {
		return;
	}
	d3_SetupLeftEdgeStep(upper1, lower1);
	if (d3_RasterVertexY[lower2] - d3_RasterVertexY[upper2] <= 0) {
		return;
	}
	d3_SetupRightEdgeStep(upper2, lower2);
	ymin += 0xffff;
	ymin >>= 16;
	d3_RasterHeightGrid = grid;
	d3_RasterHeightParam = r;
	d3_RasterRowOffset = ymin * size + base;
	flip = d3_RasterVertexY[lower1] < d3_RasterVertexY[lower2];
	if (flip) {
		count = ((d3_RasterVertexY[lower1] + 0xffff) >> 16) - ymin;
	}
	else {
		count = ((d3_RasterVertexY[lower2] + 0xffff) >> 16) - ymin;
	}
	d3_RasterizeTriangleSpans(count, size, flags, 1, ymin);
	y1 = d3_RasterVertexY[lower1];
	y2 = d3_RasterVertexY[lower2];
	if (y1 == y2) {
		return;
	}
	ymin += count;
	if (flip) {
		d3_SetupLeftEdgeStep(lower1, lower2);
		count = ((d3_RasterVertexY[lower2] + 0xffff) >> 16) - ((d3_RasterVertexY[lower1] + 0xffff) >> 16);
	}
	else {
		d3_SetupRightEdgeStep(lower2, lower1);
		count = ((y1 + 0xffff) >> 16) - ((y2 + 0xffff) >> 16);
	}
	d3_RasterizeTriangleSpans(count, size, flags, 0, ymin);
}
