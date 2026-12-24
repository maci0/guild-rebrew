#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_triangle_neighbors.h"
extern int d3_ShadowRasterColor;
extern int dd_SurfacePitch;
extern int dd_SurfacePitchPixels;
extern unsigned char d3_ShadowRows8Bit;
extern unsigned short* d3_RasterOutput16;
extern void* dd_LockedPixels;

#define NEXT_VERTEX_INDEX(i) (((int*) d3_TriangleVertexNeighbors)[(i) * 2])
#define PREVIOUS_VERTEX_INDEX(i) (((int*) d3_TriangleVertexNeighbors)[(i) * 2 + 1])
void d3_SetupShadowLeftEdgeStep(int top, int bottom);
#define CEIL_FIXED_Y(v) ((int) ((unsigned int) (v) + 65535U) >> 16)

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
