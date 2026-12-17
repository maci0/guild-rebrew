/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterVertexZ[];
extern int d3_RasterSpanZStep;
extern int d3_RasterRowOffset;
extern int d3_RasterHeightGrid;

/* clang-format off */
#include "Develop/Units/d3/d3_triangle_neighbors.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00456080 */
/* ADDRESS: GOLDDETL 0x0044b840 */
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
	int top = -1;
	float* p5 = v + 5;
	float* p4 = v + 4;
	unsigned char* cp;
	float ztmp;
	int ymin = size << 16;
	int i = 0;
	int upper1;
	int lower1;
	int upper2;
	int lower2;
	int t1;
	int flip;
	int y1;
	int y2;
	int ymid;
	int count;
	float det;
	float dy1;
	float dy2;

	det = v[4] * v[3] - v[5] * v[2] + v[1] * v[2] - v[3] * v[0] + (*p5) * v[0] - v[1] * (*p4);
	if (det > 0.0) {
		p4 = v + 4;
		cp = colors + 2;
		do {
			d3_RasterVertexX[i] = (*p4 * 65536.0f);
			d3_RasterVertexY[i] = (*p5 * 65536.0f);
			d3_RasterVertexZ[i] = *cp << 16;
			if (d3_RasterVertexY[i] <= ymin) {
				ymin = d3_RasterVertexY[i];
				top = i;
			}
			i++;
			p5 -= 2;
			p4 -= 2;
			cp--;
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
		upper1 = d3_TriangleVertexNeighbors[top].previous;
		if (d3_RasterVertexY[upper1] == ymin) {
			lower1 = d3_TriangleVertexNeighbors[upper1].previous;
			lower2 = t1;
			upper2 = top;
		}
		else {
			lower1 = upper1;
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
		t1 = colors[1];
		flip = colors[0] - t1;
		count = colors[2] - t1;
		ztmp = ((flip * dy1 - count * dy2) * (65536.0f / det));
		d3_RasterSpanZStep = ztmp;
	}
	if (d3_RasterVertexY[lower1] - d3_RasterVertexY[upper1] <= 0) {
		return;
	}
	d3_SetupLeftEdgeStep(upper1, lower1);
	if (d3_RasterVertexY[lower2] - d3_RasterVertexY[upper2] <= 0) {
		return;
	}
	d3_SetupRightEdgeStep(upper2, lower2);
	ymin = (ymin + 0xffff) >> 16;
	d3_RasterHeightGrid = grid;
	d3_RasterHeightParam = r;
	d3_RasterRowOffset = ymin * size + base;
	flip = d3_RasterVertexY[lower1] < d3_RasterVertexY[lower2];
	count = (((flip ? d3_RasterVertexY[lower1] : d3_RasterVertexY[lower2]) + 0xffff) >> 16) - ymin;
	d3_RasterizeTriangleSpans(count, size, flags, 1, ymin);
	y1 = d3_RasterVertexY[lower1];
	y2 = d3_RasterVertexY[lower2];
	if (y1 == y2) {
		return;
	}
	ymid = ymin + count;
	if (flip) {
		d3_SetupLeftEdgeStep(lower1, lower2);
		count = ((d3_RasterVertexY[lower2] + 0xffff) >> 16) - ((d3_RasterVertexY[lower1] + 0xffff) >> 16);
	}
	else {
		d3_SetupRightEdgeStep(lower2, lower1);
		count = ((y1 + 0xffff) >> 16) - ((y2 + 0xffff) >> 16);
	}
	d3_RasterizeTriangleSpans(count, size, flags, 0, ymid);
}
