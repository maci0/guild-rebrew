/* clang-format off */

#if !defined(REBREW_GOLD)
#include <stdlib.h>
#endif
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/Units/d3/d3_triangle_neighbors.h"
#include "Develop/Units/d3/d3_fixed_math.h"
/* clang-format on */

#if defined(REBREW_GOLD)
#define RASTERIZE_ROWS d3_RasterizeHeightRows
#endif

#if !defined(REBREW_GOLD)
#define RASTERIZE_ROWS d3_RasterizeTriangleSpans
#endif

#if defined(REBREW_GOLD)
#define CEIL16(v) ((int) ((unsigned int) (v) + 65535U) >> 16)
#define NEXT_VERTEX_INDEX(i) (((int*) d3_TriangleVertexNeighbors)[(i) * 2])
#define PREVIOUS_VERTEX_INDEX(i) (((int*) d3_TriangleVertexNeighbors)[(i) * 2 + 1])
#define CEIL_FIXED_Y(v) ((int) ((unsigned int) (v) + 65535U) >> 16)
#define STEP_X (d3_RasterLeftXStep)
#define STEP_Z (d3_RasterLeftStepZ)
#endif

#if !defined(REBREW_GOLD)
#define STEP_X d3_RasterLeftXStep
#define STEP_Z d3_RasterLeftZStep
#endif

#if defined(REBREW_GOLD)
#define GRID (*(char**) &d3_RasterHeightGrid)
#define HEIGHTS (*(unsigned char**) &d3_RasterRowOffset)
#define RECORD_SIZE 0x1c
#endif

#if !defined(REBREW_GOLD)
typedef struct Cell0455e60 {
	int kind;
	char pad4[0x1c - 4];
} Cell0455e60;

typedef struct DiamondCell {
	int val;
	char pad[0x18];
} DiamondCell;

#endif

#if defined(REBREW_GOLD)
extern int d3_RasterGridRadius;
void d3_RasterizeHeightRows(int rows, int stride, unsigned char flags, char capTop, int startY);
#endif

#if !defined(REBREW_GOLD)
extern int g_1040620;
extern int g_1040624;
extern int g_1042580;
extern int g_1042a0c;
extern int g_1042a1c;
extern int g_1042a20;
extern int g_1042a2c;
extern int g_1043290;
extern int g_1043298;
extern int g_10529c0;
extern int g_10529cc;
#endif

#if defined(REBREW_GOLD)
extern int d3_RasterRowWidth;
extern int d3_ShadowRasterColor;
extern int dd_SurfacePitch;
extern int dd_SurfacePitchPixels;
extern unsigned char d3_ShadowRows8Bit;
extern unsigned short* d3_RasterOutput16;
extern void* dd_LockedPixels;
void d3_SetupShadowLeftEdgeStep(int top, int bottom);
#endif
extern int d3_RasterLeftStepZ;

#if !defined(REBREW_GOLD)
void d3_RasterizeHeightSpanAndMarkGrid(
	int fixed,
	int unused,
	int kind,
	int n,
	unsigned char* heights,
	Cell0455e60* grid,
	int cx,
	int cy,
	int size,
	int r
);
void d3_FillDiamondAreaIfHeight(
	int value,
	int unused,
	int storeval,
	int count,
	unsigned char* p,
	DiamondCell* base,
	int centerX,
	int centerY,
	int stride,
	int areaRadius
);
#endif

int d3_RasterHeightParam;

#if defined(REBREW_GOLD)
unsigned char d3_ShadowRows8Bit;
int d3_RasterGridRadius;
#endif
int d3_RasterHeightGrid;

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

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00455d30 */
/* ADDRESS: GOLDDETL 0x0044b4f0 */
void d3_RasterizeTriangleSpans(int count, int stride, unsigned char flags, int unused, int startY)
{
	void (*cb)(int, int, int, int, int, int, int, int, int, int);
	int mode;
	int leftInt;
	int i;
	unsigned char hasHeight;

	i = 0;
	mode = 0;
	hasHeight = (flags & 5) != 0;
	if (hasHeight && (flags & 1) == 0) {
		mode = 11;
	}
	if (hasHeight) {
		if (flags & 2) {
			cb = d3_RasterizeHeightSpanAndMarkGrid;
		}
		else {
			cb = d3_FillDiamondAreaIfHeight;
		}
	}
	else {
		cb = d3_RasterizeFlatHeightSpan;
	}
	if (count <= 0) {
		return;
	}
	do {
		leftInt = (g_1043290 + 0xffff) >> 16;
		g_10529c0 = ((g_1043298 + 0xffff) >> 16) - leftInt;
		if (g_10529c0 > 0) {
			cb((((leftInt << 16) - g_1043290) * g_10529cc >> 16) + g_1042a20,
			   g_10529cc,
			   mode,
			   g_10529c0,
			   g_1042580 + leftInt,
			   g_1040624,
			   leftInt,
			   i + startY,
			   stride,
			   g_1040620);
		}
		g_1043290 = g_1043290 + g_1042a1c;
		g_1043298 = g_1043298 + g_1042a2c;
		g_1042a20 = g_1042a20 + g_1042a0c;
		g_1042580 = g_1042580 + stride;
		i++;
	} while (i < count);
}

/* SIZE 0x1c */
/* ADDRESS: GOLDDETL 0x0044b620 */
void d3_RasterizeHeightSpanAndMarkGrid(
	int fixed,
	int unused,
	int kind,
	int n,
	unsigned char* heights,
	Cell0455e60* grid,
	int cx,
	int cy,
	int size,
	int r
)
{
	unsigned char h;
	int y;
	int x;
	int dx;
	int i;

	if (n <= 0) {
		return;
	}
	h = (fixed >> 16);
	i = n;
	do {
		if (h >= *heights) {
			*heights = h;
			for (y = (cy - r < 0) ? 0 : cy - r; y <= ((size - 1 < cy + r) ? size - 1 : cy + r); y++) {
				dx = r - abs(cy - y);
				for (x = (cx - dx < 0) ? 0 : cx - dx; x <= ((size - 1 < cx + dx) ? size - 1 : cx + dx); x++) {
					grid[y * size + x].kind = kind;
				}
			}
		}
		heights++;
	} while (--i != 0);
}

/* ADDRESS: GOLDTL 0x00455f60 */
/* ADDRESS: GOLDDETL 0x0044b720 */
void d3_RasterizeFlatHeightSpan(int z, int dz, int mode, int w, unsigned char* dst)
{
	int i;
	unsigned char v;

	if (w > 0) {
		v = (z >> 16);
		for (i = w; i != 0; i--) {
			if (v >= *dst) {
				*dst = v;
			}
			dst++;
		}
	}
}

/* ADDRESS: GOLDTL 0x00455f80 */
/* ADDRESS: GOLDDETL 0x0044b740 */
void d3_FillDiamondAreaIfHeight(
	int value,
	int unused,
	int storeval,
	int count,
	unsigned char* p,
	DiamondCell* base,
	int centerX,
	int centerY,
	int stride,
	int areaRadius
)
{
	int v;
	int n;
	int row;
	int maxRow;
	int w;
	int i;
	int end;

	if (count <= 0) {
		return;
	}
	v = value >> 16;
	n = count;
	do {
		if ((unsigned char) v >= *p) {
			row = centerY - areaRadius;
			row = row < 0 ? 0 : row;
			maxRow = centerY + areaRadius;
			while (row <= (stride - 1 < maxRow ? stride - 1 : maxRow)) {
				w = areaRadius - abs(centerY - row);
				i = centerX - w;
				i = i < 0 ? 0 : i;
				end = centerX + w;
				while (i <= (stride - 1 < end ? stride - 1 : end)) {
					base[row * stride + i].val = storeval;
					i++;
				}
				row++;
			}
		}
		p++;
		n--;
	} while (n != 0);
}

#endif
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00459e40 */
/* ADDRESS: GOLDDE 0x00459e50 */
void d3_SetupLeftEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int slope;
	int prestep;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		slope = 0x40000000 / dy;
		STEP_X = imul14(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], slope);
		STEP_Z = imul14(d3_RasterVertexZ[botIdx] - d3_RasterVertexZ[topIdx], slope);
	}
	else {
		STEP_X = idiv16(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], dy);
		STEP_Z = idiv16(d3_RasterVertexZ[botIdx] - d3_RasterVertexZ[topIdx], dy);
	}
	prestep = ((d3_RasterVertexY[topIdx] + 0xffff) & ~0xffff) - d3_RasterVertexY[topIdx];
	d3_RasterLeftX = d3_RasterVertexX[topIdx] + imul16(prestep, STEP_X);
	d3_RasterLeftZ = d3_RasterVertexZ[topIdx] + imul16(prestep, STEP_Z);
}

#endif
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

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0045a660 */
/* ADDRESS: GOLDDE 0x0045a670 */
void d3_SetupShadowLeftEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int prestep;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		dy = 0x40000000 / dy;
		d3_RasterLeftXStep = imul14(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], dy);
	}
	else {
		d3_RasterLeftXStep = idiv16(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], dy);
	}
	prestep = ((d3_RasterVertexY[topIdx] + 0xffff) & ~0xffff) - d3_RasterVertexY[topIdx];
	d3_RasterLeftX = d3_RasterVertexX[topIdx] + imul16(prestep, d3_RasterLeftXStep);
}

/* Inferred: fills successive triangle spans in the selected 8/16-bit target. */
/* ADDRESS: GOLD 0x0045a730 */
/* ADDRESS: GOLDDE 0x0045a740 */
void d3_FillFlatTriangleRows(int rows)
{
	int left;
	int count;

	if (d3_ShadowRows8Bit) {
		for (count = rows; count > 0; count--) {
			left = CEIL16(d3_RasterLeftX);
			d3_RasterRowWidth = CEIL16(d3_RasterRightX) - left;
			if (d3_RasterRowWidth > 0) {
				unsigned char* dst = *(unsigned char**) &d3_RasterRowOffset + left;
#ifdef NOASM
				int k;

				for (k = 0; k < d3_RasterRowWidth; k++) {
					dst[k] = (unsigned char) d3_ShadowRasterColor;
				}
#else
				/* clang-format off */
				/* Fills the span bytewise. */
				__asm {
					mov edi, dst                  ; edi = first pixel
					mov ecx, d3_RasterRowWidth    ; ecx = pixels in the span
					mov eax, d3_ShadowRasterColor ; al = colour
					rep stosb                     ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			d3_RasterLeftX += d3_RasterLeftXStep;
			d3_RasterRightX += d3_RasterRightXStep;
			d3_RasterRowOffset += dd_SurfacePitch;
		}
	}
	else {
		for (count = rows; count > 0; count--) {
			left = CEIL16(d3_RasterLeftX);
			d3_RasterRowWidth = CEIL16(d3_RasterRightX) - left;
			if (d3_RasterRowWidth > 0) {
				unsigned short* dst = d3_RasterOutput16 + left;
#ifdef NOASM
				int k;

				for (k = 0; k < d3_RasterRowWidth; k++) {
					dst[k] = (unsigned short) d3_ShadowRasterColor;
				}
#else
				/* clang-format off */
				/* Fills the span one 16-bit pixel at a time. */
				__asm {
					mov edi, dst                  ; edi = first pixel
					mov ecx, d3_RasterRowWidth    ; ecx = pixels in the span
					mov eax, d3_ShadowRasterColor ; ax = colour
					rep stosw                     ; fill one word at a time
				}
				/* clang-format on */
#endif
			}
			d3_RasterLeftX += d3_RasterLeftXStep;
			d3_RasterRightX += d3_RasterRightXStep;
			d3_RasterOutput16 += dd_SurfacePitchPixels;
		}
	}
}

/* Inferred: projected mesh-face coverage for the locked shadow texture. */
/* ADDRESS: GOLD 0x0045a870 */
/* ADDRESS: GOLDDE 0x0045a880 */
void d3_RasterizeShadowTriangle(char* face, unsigned char depth, int size)
{
	int* reverse_vertex_cursor;
	int top_vertex_index, top_y_fixed, texture_limit_fixed, i, t1, right_end_scanline;
	int left_top_vertex, left_bottom_vertex, right_top_vertex, right_bottom_vertex, left_edge_ends_first,
		scanline_count;
	unsigned char uses_8bit_rows;
	int edge_height;
	int texture_max_fixed;

	texture_limit_fixed = size << 16;
	top_y_fixed = size << 16;
	if ((((float**) face)[0][5] - ((float**) face)[2][5]) * (((float**) face)[0][4] - ((float**) face)[1][4]) <
		((((float**) face)[0][5] - ((float**) face)[1][5]) * (((float**) face)[0][4] - ((float**) face)[2][4]))) {
		if (!(face[0x26] & 4)) {
			return;
		}
		reverse_vertex_cursor = (int*) (face + 8);
		for (i = 0; i < 3; i++, reverse_vertex_cursor--) {
			d3_RasterVertexX[i] = (int) (((float*) *reverse_vertex_cursor)[4] * 65536.0f);
			t1 = (int) (((float*) *reverse_vertex_cursor)[5] * 65536.0f);
			d3_RasterVertexY[i] = t1;
			if (t1 <= top_y_fixed) {
				top_y_fixed = t1;
				top_vertex_index = i;
			}
		}
	}
	else {
		for (i = 0; i < 3; i++) {
			d3_RasterVertexX[i] = (int) (((float*) ((float**) face)[i])[4] * 65536.0f);
			t1 = (int) (((float*) ((float**) face)[i])[5] * 65536.0f);
			d3_RasterVertexY[i] = t1;
			if (t1 <= top_y_fixed) {
				top_y_fixed = t1;
				top_vertex_index = i;
			}
		}
	}
	texture_max_fixed = texture_limit_fixed - 1;
	for (i = 0; i < 3; i++) {
		if (d3_RasterVertexX[i] < 0 || d3_RasterVertexX[i] > texture_max_fixed || d3_RasterVertexY[i] < 0 ||
			d3_RasterVertexY[i] > texture_max_fixed) {
			goto exit_func;
		}
	}
	if (d3_RasterVertexY[NEXT_VERTEX_INDEX(top_vertex_index)] == top_y_fixed) {
		left_bottom_vertex = PREVIOUS_VERTEX_INDEX(top_vertex_index);
		left_top_vertex = top_vertex_index;
		right_top_vertex = NEXT_VERTEX_INDEX(top_vertex_index);
		right_bottom_vertex = NEXT_VERTEX_INDEX(right_top_vertex);
	}
	else if (d3_RasterVertexY[PREVIOUS_VERTEX_INDEX(top_vertex_index)] == top_y_fixed) {
		left_top_vertex = PREVIOUS_VERTEX_INDEX(top_vertex_index);
		left_bottom_vertex = PREVIOUS_VERTEX_INDEX(left_top_vertex);
		right_top_vertex = top_vertex_index;
		right_bottom_vertex = NEXT_VERTEX_INDEX(top_vertex_index);
	}
	else {
		left_bottom_vertex = PREVIOUS_VERTEX_INDEX(top_vertex_index);
		left_top_vertex = top_vertex_index;
		right_top_vertex = top_vertex_index;
		right_bottom_vertex = NEXT_VERTEX_INDEX(top_vertex_index);
	}
	if ((edge_height = d3_RasterVertexY[left_bottom_vertex] - d3_RasterVertexY[left_top_vertex]) <= 0) {
		goto exit_func;
	}
	d3_SetupShadowLeftEdgeStep(left_top_vertex, left_bottom_vertex);
	if ((edge_height = d3_RasterVertexY[right_bottom_vertex] - d3_RasterVertexY[right_top_vertex]) <= 0) {
		goto exit_func;
	}
	d3_SetupRightEdgeStep(right_top_vertex, right_bottom_vertex);
	uses_8bit_rows = depth <= 8;
	d3_ShadowRows8Bit = uses_8bit_rows;
	if (uses_8bit_rows) {
		*(unsigned char**) &d3_RasterRowOffset =
			*(unsigned char**) &dd_LockedPixels + CEIL_FIXED_Y(top_y_fixed) * *(int*) &dd_SurfacePitch;
		d3_ShadowRasterColor = 1;
	}
	else {
		d3_RasterOutput16 =
			*(unsigned short**) &dd_LockedPixels + CEIL_FIXED_Y(top_y_fixed) * *(int*) &dd_SurfacePitchPixels;
		d3_ShadowRasterColor = 0xffff;
	}
	left_edge_ends_first = d3_RasterVertexY[left_bottom_vertex] < d3_RasterVertexY[right_bottom_vertex];
	if (left_edge_ends_first) {
		scanline_count = CEIL_FIXED_Y(d3_RasterVertexY[left_bottom_vertex]) - CEIL_FIXED_Y(top_y_fixed);
	}
	else {
		scanline_count = CEIL_FIXED_Y(d3_RasterVertexY[right_bottom_vertex]) - CEIL_FIXED_Y(top_y_fixed);
	}
	d3_FillFlatTriangleRows(scanline_count);
	if (d3_RasterVertexY[left_bottom_vertex] == d3_RasterVertexY[right_bottom_vertex]) {
		goto exit_func;
	}
	if (left_edge_ends_first) {
		d3_SetupShadowLeftEdgeStep(left_bottom_vertex, right_bottom_vertex);
		t1 = CEIL_FIXED_Y(d3_RasterVertexY[left_bottom_vertex]);
		right_end_scanline = CEIL_FIXED_Y(d3_RasterVertexY[right_bottom_vertex]);
		scanline_count = right_end_scanline - t1;
	}
	else {
		d3_SetupRightEdgeStep(right_bottom_vertex, left_bottom_vertex);
		right_end_scanline = CEIL_FIXED_Y(d3_RasterVertexY[right_bottom_vertex]);
		t1 = CEIL_FIXED_Y(d3_RasterVertexY[left_bottom_vertex]);
		scanline_count = t1 - right_end_scanline;
	}
	d3_FillFlatTriangleRows(scanline_count);
exit_func:;
}

#endif
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00456400 */
/* ADDRESS: GOLDDETL 0x0044bbc0 */
void d3_SetupLeftEdgeStep(int topIdx, int botIdx)
{
	int dy;
	int slope;
	int prestep;

	dy = d3_RasterVertexY[botIdx] - d3_RasterVertexY[topIdx];
	if (dy < 0x10000) {
		slope = 0x40000000 / dy;
		STEP_X = imul14(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], slope);
		STEP_Z = imul14(d3_RasterVertexZ[botIdx] - d3_RasterVertexZ[topIdx], slope);
	}
	else {
		STEP_X = idiv16(d3_RasterVertexX[botIdx] - d3_RasterVertexX[topIdx], dy);
		STEP_Z = idiv16(d3_RasterVertexZ[botIdx] - d3_RasterVertexZ[topIdx], dy);
	}
	prestep = ((d3_RasterVertexY[topIdx] + 0xffff) & ~0xffff) - d3_RasterVertexY[topIdx];
	d3_RasterLeftX = d3_RasterVertexX[topIdx] + imul16(prestep, STEP_X);
	d3_RasterLeftZ = d3_RasterVertexZ[topIdx] + imul16(prestep, STEP_Z);
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00459f80 */
/* d3_FillVertexRecordValues: fill stride-0x1c slots with val. */
/* ADDRESS: GOLDDE 0x00459f90 */
void d3_FillVertexRecordValues(int val, int n, int* out)
{
	int i;
	for (i = 0; i < n; i++) {
		*out = val;
		out += 0x1c / 4;
	}
}

/* Writes the integer part of the 16.16 height z, stepped by step, to width bytes. */
__inline static void d3_FillHeightSpan(int z, int width, unsigned char* heights, int step)
{
#ifdef NOASM
	unsigned int height = ((unsigned int) z >> 16) | ((unsigned int) z << 16);
	unsigned int delta = ((unsigned int) step >> 16) | ((unsigned int) step << 16);
	unsigned int carry = 0;
	unsigned int sum;

	do {
		*heights++ = (unsigned char) height;
		sum = height + delta + carry;
		carry = carry ? sum <= height : sum < height;
		height = sum;
	} while (--width != 0);
#else
	/* clang-format off */
	__asm {
		mov eax, z              ; eax = height
		mov edx, width          ; edx = count
		mov ebx, heights        ; ebx = destination
		mov ecx, step           ; ecx = step
		ror eax, 16             ; fraction in the high word
		ror ecx, 16
		clc                     ; no carry yet
	next:
		mov byte ptr [ebx], al  ; integer part
		adc eax, ecx            ; the carry of the fraction enters the integer part
		inc ebx
		dec edx                 ; inc and dec keep the carry
		jnz next
	}
	/* clang-format on */
#endif
}

/* Inferred name. */
/* ADDRESS: GOLD 0x00459fa0 */
/* ADDRESS: GOLDDE 0x00459fb0 */
void d3_RasterizeHeightRows(int rows, int stride, unsigned char flags, char capTop, int startY)
{
	char capped;
	char mark;
	int capValue;
	int value;
	int row;
	int lastX;
	int lastWidth;
	char* lastGrid;
	int left;
	int x;
	int k;
	int span;
	int inset;

	value = 0;
	capValue = 0;
	capped = 0;
	mark = (flags & 5) != 0;
	if (mark && !(flags & 1)) {
		value = capValue = 11;
	}
	lastX = -1;
	for (row = 0; row < rows; row++) {
		left = (d3_RasterLeftX + 0xffff) >> 16;
		d3_RasterRowWidth = ((d3_RasterRightX + 0xffff) >> 16) - left;
		if (d3_RasterRowWidth > 0) {
			lastX = left;
			lastWidth = d3_RasterRowWidth;
			lastGrid = GRID;
			if (flags & 2) {
				d3_FillHeightSpan(
					d3_RasterLeftZ + imul16((left << 16) - d3_RasterLeftX, d3_RasterSpanZStep),
					d3_RasterRowWidth,
					HEIGHTS + left,
					d3_RasterSpanZStep
				);
			}
			if (mark) {
				if (d3_RasterGridRadius > 0) {
					x = left - d3_RasterGridRadius;
					x = x <= 0 ? 0 : x;
					span = d3_RasterRowWidth + d3_RasterGridRadius * 2;
					span = span < stride - left ? span : stride - left;
					d3_FillVertexRecordValues(capValue, span, (int*) (GRID + x * RECORD_SIZE));
					if (capTop && !capped) {
						for (k = d3_RasterGridRadius; k > 0; k--) {
							if (row - k + startY > 0) {
								inset = d3_RasterGridRadius - k;
								x = left - inset;
								x = x <= 0 ? 0 : x;
								span = d3_RasterRowWidth + inset * 2;
								span = span < stride - left ? span : stride - left;
								d3_FillVertexRecordValues(
									capValue,
									span,
									(int*) (GRID + (x - k * stride) * RECORD_SIZE)
								);
							}
						}
						capped = 1;
					}
				}
				d3_FillVertexRecordValues(value, d3_RasterRowWidth, (int*) (GRID + left * RECORD_SIZE));
			}
		}
		d3_RasterLeftX += d3_RasterLeftXStep;
		d3_RasterRightX += d3_RasterRightXStep;
		d3_RasterLeftZ += d3_RasterLeftStepZ;
		HEIGHTS += stride;
		GRID += stride * RECORD_SIZE;
	}
	if (lastX >= 0 && mark) {
		for (k = d3_RasterGridRadius; k > 0; k--) {
			if (k + rows + startY <= stride) {
				inset = d3_RasterGridRadius - k;
				x = lastX - inset;
				x = x <= 0 ? 0 : x;
				span = lastWidth + inset * 2;
				d3_FillVertexRecordValues(
					capValue,
					span < stride - lastX ? span : stride - lastX,
					(int*) (lastGrid + (x + k * stride) * RECORD_SIZE)
				);
			}
		}
	}
}

#endif
