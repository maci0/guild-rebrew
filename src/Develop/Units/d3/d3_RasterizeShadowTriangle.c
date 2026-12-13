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
	float *v0, *v2, *v1;
	int limit, top, flip, i, t1, t2;
	int upper1, lower1, upper2, lower2, start, count;
	unsigned char flip8;

	limit = size << 16;
	size <<= 16;
	v0 = ((float**) face)[0];
	v2 = ((float**) face)[2];
	v1 = ((float**) face)[1];
	if ((v0[4] - v1[4]) * (v0[5] - v2[5]) < (v0[4] - v2[4]) * (v0[5] - v1[5])) {
		if (!(face[0x26] & 4)) {
			return;
		}
		for (i = 0; i < 3; i++) {
			d3_RasterVertexX[i] = (int) (((float**) face)[2 - i][4] * 65536.0f);
			d3_RasterVertexY[i] = (int) (((float**) face)[2 - i][5] * 65536.0f);
			if (d3_RasterVertexY[i] <= size) {
				size = d3_RasterVertexY[i];
				top = i;
			}
		}
	}
	else {
		for (i = 0; i < 3; i++) {
			d3_RasterVertexX[i] = (int) (((float**) face)[i][4] * 65536.0f);
			d3_RasterVertexY[i] = (int) (((float**) face)[i][5] * 65536.0f);
			if (d3_RasterVertexY[i] <= size) {
				size = d3_RasterVertexY[i];
				top = i;
			}
		}
	}
	for (i = 0; i < 3; i++) {
		if (d3_RasterVertexX[i] < 0 || d3_RasterVertexX[i] > limit - 1 || d3_RasterVertexY[i] < 0 ||
			d3_RasterVertexY[i] > limit - 1) {
			goto exit_func;
		}
	}
	upper2 = top;
	lower2 = NEXT(top);
	t1 = lower2;
	if (d3_RasterVertexY[t1] == size) {
		lower1 = PREV(top);
		upper1 = top;
		upper2 = t1;
		lower2 = NEXT(upper2);
	}
	else {
		t2 = PREV(top);
		if (d3_RasterVertexY[t2] == size) {
			lower1 = PREV(t2);
			upper1 = t2;
		}
		else {
			lower1 = t2;
			upper1 = top;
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
	start = (size + 65535) >> 16;
	flip8 = depth <= 8;
	*(unsigned char*) 0xfb9268 = flip8;
	if (flip8) {
		*(int*) 0xfe75ac = 1;
		*(unsigned char**) 0xfc2940 = start * *(int*) 0x1463588 + *(unsigned char**) 0x1463590;
	}
	else {
		*(int*) 0xfe75ac = 0xffff;
		*(unsigned short**) 0xfe73b0 = *(unsigned short**) 0x1463590 + start * *(int*) 0x14661a0;
	}
	flip = d3_RasterVertexY[lower1] < d3_RasterVertexY[lower2];
	count = (flip ? CEIL16(d3_RasterVertexY[lower1]) : CEIL16(d3_RasterVertexY[lower2])) - start;
	d3_FillFlatTriangleRows(count);
	if (d3_RasterVertexY[lower1] == d3_RasterVertexY[lower2]) {
		goto exit_func;
	}
	if (flip) {
		LEFT(lower1, lower2);
		d3_FillFlatTriangleRows(CEIL16(d3_RasterVertexY[lower2]) - CEIL16(d3_RasterVertexY[lower1]));
	}
	else {
		RIGHT(lower2, lower1);
		d3_FillFlatTriangleRows(CEIL16(d3_RasterVertexY[lower1]) - CEIL16(d3_RasterVertexY[lower2]));
	}
	d3_FillFlatTriangleRows(count);
exit_func:;
}
