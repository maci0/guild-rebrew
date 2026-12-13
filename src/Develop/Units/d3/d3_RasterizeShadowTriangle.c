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
	float *v0, *v1, *v2, *vertex, **vp;
	int top, ymin, limit, i, j, k, m, source, t1, t2;
	int upper1, lower1, upper2, lower2, y1, y2, start, flip, count;

	v2 = ((float**) face)[2];
	v1 = ((float**) face)[1];
	ymin = size << 16;
	limit = ymin;
	top = depth;
	v0 = ((float**) face)[0];
	if ((v0[5] - v2[5]) * (v0[4] - v1[4]) < (v0[5] - v1[5]) * (v0[4] - v2[4])) {
		if (!(face[0x26] & 4)) {
			return;
		}
		for (j = 0; j < 3; j++) {
			source = 2 - j;
			vertex = ((float**) face)[source];
			X[j] = (int) (vertex[4] * 65536.0f);
			Y[j] = (int) (vertex[5] * 65536.0f);
			if (Y[j] <= ymin) {
				ymin = Y[j];
				top = j;
			}
		}
	}
	else {
		vp = (float**) face;
		for (k = 0; k < 3; k++) {
			vertex = *vp++;
			X[k] = (int) (vertex[4] * 65536.0f);
			Y[k] = (int) (vertex[5] * 65536.0f);
			if (Y[k] <= ymin) {
				ymin = Y[k];
				top = k;
			}
		}
	}
	for (m = 0; m < 3; m++) {
		if (X[m] < 0 || X[m] > limit - 1 || Y[m] < 0 || Y[m] > limit - 1) {
			goto exit_func;
		}
	}
	t1 = NEXT(top);
	if (Y[t1] == ymin) {
		lower1 = PREV(top);
		upper1 = top;
		upper2 = t1;
		lower2 = NEXT(upper2);
	}
	else {
		t2 = PREV(top);
		if (Y[t2] == ymin) {
			upper1 = t2;
			lower1 = PREV(t2);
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
	if (Y[lower1] - Y[upper1] <= 0) {
		goto exit_func;
	}
	LEFT(upper1, lower1);
	if (Y[lower2] - Y[upper2] <= 0) {
		goto exit_func;
	}
	RIGHT(upper2, lower2);
	start = (ymin + 65535) >> 16;
	t1 = depth <= 8;
	*(unsigned char*) 0xfb9268 = t1;
	if (t1) {
		*(int*) 0xfe75ac = 1;
		*(unsigned char**) 0xfc2940 = *(unsigned char**) 0x1463590 + start * *(int*) 0x1463588;
	}
	else {
		*(int*) 0xfe75ac = 0xffff;
		*(unsigned short**) 0xfe73b0 = *(unsigned short**) 0x1463590 + start * *(int*) 0x14661a0;
	}
	flip = Y[lower1] < Y[lower2];
	count = ((flip ? Y[lower1] + 65535 : Y[lower2] + 65535) >> 16) - start;
	d3_FillFlatTriangleRows(count);
	if (Y[lower1] == Y[lower2]) {
		goto exit_func;
	}
	if (flip) {
		LEFT(lower1, lower2);
		t1 = (Y[lower2] + 65535) >> 16;
		t2 = (Y[lower1] + 65535) >> 16;
		count = t1 - t2;
	}
	else {
		RIGHT(lower2, lower1);
		t1 = (Y[lower1] + 65535) >> 16;
		t2 = (Y[lower2] + 65535) >> 16;
		count = t1 - t2;
	}
	d3_FillFlatTriangleRows(count);
exit_func:;
}
