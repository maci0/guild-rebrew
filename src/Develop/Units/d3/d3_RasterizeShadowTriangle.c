#include "Develop/Units/d3/d3_object.h"

#define X ((int*)0xfc50d0)
#define Y ((int*)0xfc50e0)
#define NEXT(i) (((int*)0x5eba80)[(i)*2])
#define PREV(i) (((int*)0x5eba80)[(i)*2+1])
#define LEFT(a,b) ((void (*)(int,int))0x45a660)(a,b)
#define RIGHT(a,b) ((void (*)(int,int))0x459d70)(a,b)
#define CEIL16(v) ((int)((unsigned int)(v)+65535U)>>16)

/* Inferred: projected mesh-face coverage for the locked shadow texture. */
/* ADDRESS: GOLD 0x0045a870 */
void d3_RasterizeShadowTriangle(char* face, unsigned char depth, int size)
{
	float *v0, *v1, *v2;
	int* vertex;
	int top, ymin, limit, i, t1, t2;
	int upper1, lower1, upper2, lower2, y1, y2, start, flip, count;
	unsigned char source;
	int pad;

	limit = size << 16;
	ymin = size << 16;
	v2 = ((float**) face)[2];
	v1 = ((float**) face)[1];
	v0 = ((float**) face)[0];
	if ((v0[5] - v2[5]) * (v0[4] - v1[4]) > (v0[5] - v1[5]) * (v0[4] - v2[4])) {
		if (!(face[0x26] & 4)) {
			return;
		}
		vertex = (int*) (face + 8);
		for (i = 0; i < 3; i++) {
			d3_RasterVertexX[i] = (int) (((float*) *vertex)[4] * 65536.0f);
			t1 = (int) (((float*) *vertex)[5] * 65536.0f);
			d3_RasterVertexY[i] = t1;
			if (t1 <= ymin) {
				ymin = t1;
				top = i;
			}
			vertex--;
		}
	}
	else {
		for (i = 0; i < 3; i++) {
			d3_RasterVertexX[i] = (int) (((float*) ((float**) face)[i])[4] * 65536.0f);
			t1 = (int) (((float*) ((float**) face)[i])[5] * 65536.0f);
			d3_RasterVertexY[i] = t1;
			if (t1 <= ymin) {
				ymin = t1;
				top = i;
			}
		}
	}
	limit--;
	for (i = 0; i < 3; i++) {
		if (d3_RasterVertexX[i] < 0 || d3_RasterVertexX[i] > limit || d3_RasterVertexY[i] < 0 ||
			d3_RasterVertexY[i] > limit) {
			goto exit_func;
		}
	}
	t1 = NEXT(top);
	if (d3_RasterVertexY[t1] == ymin) {
		lower1 = PREV(top);
		upper1 = top;
		upper2 = t1;
		lower2 = NEXT(t1);
	}
	else {
		if (d3_RasterVertexY[PREV(top)] == ymin) {
			upper1 = PREV(top);
			lower1 = NEXT(upper1);
			upper2 = top;
			lower2 = t1;
		}
		else {
			lower1 = PREV(top);
			upper1 = top;
			upper2 = top;
			lower2 = t1;
		}
	}
	if (d3_RasterVertexY[lower1] - d3_RasterVertexY[upper1] <= 0) {
		goto exit_func;
	}
	LEFT(upper1, lower1);
	if (d3_RasterVertexY[lower2] - d3_RasterVertexY[upper2] <= 0) {
		goto exit_func;
	}
	RIGHT(upper2, lower2);
	source = depth <= 8;
	start = CEIL16(ymin);
	*(unsigned char*) 0xfb9268 = source;
	if (source) {
		*(unsigned char**) 0xfc2940 = *(unsigned char**) 0x1463590 + start * *(int*) 0x1463588;
		*(int*) 0xfe75ac = 1;
	}
	else {
		*(unsigned short**) 0xfe73b0 = *(unsigned short**) 0x1463590 + start * 2 * *(int*) 0x14661a0 / 2;
		*(int*) 0xfe75ac = 0xffff;
	}
	flip = d3_RasterVertexY[lower1] < d3_RasterVertexY[lower2];
	if (flip) {
		count = CEIL16(d3_RasterVertexY[lower1]) - start;
	}
	else {
		count = CEIL16(d3_RasterVertexY[lower2]) - start;
	}
	d3_FillFlatTriangleRows(count);
	if (d3_RasterVertexY[lower1] == d3_RasterVertexY[lower2]) {
		goto exit_func;
	}
	if (flip) {
		LEFT(lower1, lower2);
		t1 = CEIL16(d3_RasterVertexY[lower1]);
		t2 = CEIL16(d3_RasterVertexY[lower2]);
		count = t2 - t1;
	}
	else {
		RIGHT(lower2, lower1);
		t2 = CEIL16(d3_RasterVertexY[lower2]);
		t1 = CEIL16(d3_RasterVertexY[lower1]);
		count = t1 - t2;
	}
	d3_FillFlatTriangleRows(count);
exit_func:;
}
