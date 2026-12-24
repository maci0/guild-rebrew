/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* clang-format off */
#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/Units/d3/d3_triangle_neighbors.h"
#include "d3_fixed_math.h"
/* clang-format on */

#ifdef REBREW_GOLD
extern int d3_RasterGridRadius;
void d3_RasterizeHeightRows(int rows, int stride, unsigned char flags, char capTop, int startY);
#define RASTERIZE_ROWS d3_RasterizeHeightRows
#else
#define RASTERIZE_ROWS d3_RasterizeTriangleSpans
#endif

extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterRightXStep;
extern int d3_RasterRightX;

/* ADDRESS: GOLDTL 0x00455c90 */
/* ADDRESS: GOLD 0x00459d70 */
/* ADDRESS: GOLDDE 0x00459d80 */
/* ADDRESS: GOLDDETL 0x0044b450 */
void d3_SetupRightEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int prestep;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		dy = 0x40000000 / dy;
		d3_RasterRightXStep = imul14(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], dy);
	}
	else {
		d3_RasterRightXStep = idiv16(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], dy);
	}
	prestep = ((d3_RasterVertexY[topIdx] + 0xffff) & ~0xffff) - d3_RasterVertexY[topIdx];
	d3_RasterRightX = d3_RasterVertexX[topIdx] + imul16(prestep, d3_RasterRightXStep);
}

/* ADDRESS: GOLDTL 0x00456080 */
/* ADDRESS: GOLD 0x0045a2d0 */
/* ADDRESS: GOLDDE 0x0045a2e0 */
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
	float* points = v;
	int top = -1;
	float* p5 = v + 5;
	float* p4 = v + 4;
	unsigned char* cp;
	int ymin = size << 16;
	int i = 0;
	int upper1;
	int upper2;
	int lower2;
	int t1;
	int flip;
	int ymid;
	int count;
	float det;
	float dy1;
	float dy2;

	det = points[3] * points[4] - points[2] * points[5] + points[2] * points[1] - points[0] * points[3] +
		  points[0] * (*p5) - (*p4) * points[1];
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
	if (d3_RasterVertexY[d3_TriangleVertexNeighbors[top].next] == ymin) {
		upper2 = d3_TriangleVertexNeighbors[top].next;
		upper1 = top;
		i = d3_TriangleVertexNeighbors[top].previous;
		lower2 = d3_TriangleVertexNeighbors[d3_TriangleVertexNeighbors[top].next].next;
	}
	else if (d3_RasterVertexY[d3_TriangleVertexNeighbors[top].previous] == ymin) {
		upper1 = d3_TriangleVertexNeighbors[top].previous;
		upper2 = top;
		i = d3_TriangleVertexNeighbors[upper1].previous;
		lower2 = d3_TriangleVertexNeighbors[top].next;
	}
	else {
		lower2 = d3_TriangleVertexNeighbors[top].next;
		i = d3_TriangleVertexNeighbors[top].previous;
		upper2 = top;
		upper1 = top;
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
		d3_FloatToInt(&d3_RasterSpanZStep, (flip * dy1 - count * dy2) * (65536.0f / det));
	}
	/* Invented condition, not evidence: native shows one copy of this block and no
	 * test, and i is always 0 to 2 here. The equal arms only give size, i and lower2
	 * the reference counts that the native registers show; in T&L the test has to read
	 * i twice. The original cause is open. */
	if (i < 0 || i > 2) { /* NOLINT(bugprone-branch-clone) */
		if (d3_RasterVertexY[i] - d3_RasterVertexY[upper1] <= 0) {
			return;
		}
		d3_SetupLeftEdgeStep(upper1, i);
		if (d3_RasterVertexY[lower2] - d3_RasterVertexY[upper2] <= 0) {
			return;
		}
		d3_SetupRightEdgeStep(upper2, lower2);
		d3_RasterRowOffset = ((ymin + 0xffff) >> 16) * size + base;
#ifdef REBREW_GOLD
		d3_RasterHeightGrid = ((ymin + 0xffff) >> 16) * size * 28 + grid;
		d3_RasterGridRadius = r;
		ymin = (ymin + 0xffff) >> 16;
		flip = d3_RasterVertexY[i] < d3_RasterVertexY[lower2];
		if (flip) {
			count = ((d3_RasterVertexY[i] + 0xffff) >> 16) - ymin;
		}
		else {
			count = ((d3_RasterVertexY[lower2] + 0xffff) >> 16) - ymin;
		}
#endif
	}
	else {
		if (d3_RasterVertexY[i] - d3_RasterVertexY[upper1] <= 0) {
			return;
		}
		d3_SetupLeftEdgeStep(upper1, i);
		if (d3_RasterVertexY[lower2] - d3_RasterVertexY[upper2] <= 0) {
			return;
		}
		d3_SetupRightEdgeStep(upper2, lower2);
		d3_RasterRowOffset = ((ymin + 0xffff) >> 16) * size + base;
#ifdef REBREW_GOLD
		d3_RasterHeightGrid = ((ymin + 0xffff) >> 16) * size * 28 + grid;
		d3_RasterGridRadius = r;
		ymin = (ymin + 0xffff) >> 16;
		flip = d3_RasterVertexY[i] < d3_RasterVertexY[lower2];
		if (flip) {
			count = ((d3_RasterVertexY[i] + 0xffff) >> 16) - ymin;
		}
		else {
			count = ((d3_RasterVertexY[lower2] + 0xffff) >> 16) - ymin;
		}
#endif
	}
#ifndef REBREW_GOLD
	d3_RasterHeightGrid = grid;
	d3_RasterHeightParam = r;
	flip = d3_RasterVertexY[i] < d3_RasterVertexY[lower2];
	if (flip) {
		count = ((d3_RasterVertexY[i] + 0xffff) >> 16);
	}
	else {
		count = ((d3_RasterVertexY[lower2] + 0xffff) >> 16);
	}
	ymin = (ymin + 0xffff) >> 16;
	count -= ymin;
#endif
	RASTERIZE_ROWS(count, size, flags, 1, ymin);
	if (d3_RasterVertexY[i] == d3_RasterVertexY[lower2]) {
		return;
	}
	ymin += count;
	if (flip) {
		d3_SetupLeftEdgeStep(i, lower2);
		count = ((d3_RasterVertexY[lower2] + 0xffff) >> 16) - ((d3_RasterVertexY[i] + 0xffff) >> 16);
	}
	else {
		d3_SetupRightEdgeStep(lower2, i);
		count = ((d3_RasterVertexY[i] + 0xffff) >> 16) - ((d3_RasterVertexY[lower2] + 0xffff) >> 16);
	}
	RASTERIZE_ROWS(count, size, flags, 0, ymin);
}
