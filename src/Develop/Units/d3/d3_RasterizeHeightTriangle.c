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
	int ymin;
	int i;
	int upper1;
	int lower1;
	int upper2;
	int lower2;
	int t1;
	int t2;
	int flip;
	int y1;
	int y2;
	int ymid;
	int count;
	float det;
	float dy1;
	float dy2;

	ymin = size << 16;
	det = v[3] * v[4] - v[2] * v[5] + v[2] * v[1] - v[0] * v[3] + v[0] * v[5] - v[4] * v[1];
	i = 0;
	top = -1;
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
	if (top == -1) {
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
	t1 = d3_TriangleVertexNeighbors[top].next;
	if (d3_RasterVertexY[t1] == ymin) {
		lower1 = d3_TriangleVertexNeighbors[top].previous;
		upper2 = t1;
		lower2 = d3_TriangleVertexNeighbors[t1].next;
		upper1 = top;
	}
	else {
		t2 = d3_TriangleVertexNeighbors[top].previous;
		if (d3_RasterVertexY[t2] == ymin) {
			lower1 = d3_TriangleVertexNeighbors[t2].previous;
			upper1 = t2;
			upper2 = top;
			lower2 = t1;
		}
		else {
			lower1 = t2;
			upper1 = top;
			upper2 = top;
			lower2 = t1;
		}
	}
	dy1 = v[5] - v[3];
	dy2 = v[1] - v[3];
	det = (v[0] - v[2]) * dy1 - (v[4] - v[2]) * dy2;
	if (det == 0.0f) {
		d3_RasterSpanZStep = 0;
	}
	else {
		det = ((colors[0] - colors[1]) * dy1 - (colors[2] - colors[1]) * dy2) * (65536.0f / det);
		d3_RasterSpanZStep = det;
	}
	if (d3_RasterVertexY[lower1] - d3_RasterVertexY[upper1] <= 0) {
		return;
	}
	d3_SetupLeftEdgeStep(upper1, lower1);
	y2 = d3_RasterVertexY[lower2];
	if (y2 - d3_RasterVertexY[upper2] <= 0) {
		return;
	}
	d3_SetupRightEdgeStep(upper2, lower2);
	ymin = (ymin + 0xffff) >> 16;
	d3_RasterRowOffset = ymin * size + base;
	d3_RasterHeightGrid = grid;
	d3_RasterHeightParam = r;
	y1 = d3_RasterVertexY[lower1];
	flip = y1 < y2;
	count = (((flip ? y1 : y2) + 0xffff) >> 16) - ymin;
	d3_RasterizeTriangleSpans(count, size, flags, 1, ymin);
	y1 = d3_RasterVertexY[lower1];
	y2 = d3_RasterVertexY[lower2];
	if (y1 == y2) {
		return;
	}
	ymid = ymin + count;
	if (!flip) {
		d3_SetupRightEdgeStep(lower2, lower1);
		count = ((y1 + 0xffff) >> 16) - ((y2 + 0xffff) >> 16);
	}
	else {
		d3_SetupLeftEdgeStep(lower1, lower2);
		count = ((y2 + 0xffff) >> 16) - ((y1 + 0xffff) >> 16);
	}
	d3_RasterizeTriangleSpans(count, size, flags, 0, ymid);
}
