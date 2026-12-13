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

	v0 = ((float**) face)[0];
	v1 = ((float**) face)[1];
	v2 = ((float**) face)[2];
	ymin = size << 16;
	limit = ymin - 1;
	if ((v0[5] - v2[5]) * (v0[4] - v1[4]) < (v0[5] - v1[5]) * (v0[4] - v2[4])) {
		if (!(face[0x26] & 4)) {
			return;
		}
		vertex = (int*) (face + 8);
		for (i = 0; i < 3; i++) {
			X[i] = (int) (((float*) *vertex)[4] * 65536.0f);
			Y[i] = (int) (((float*) *vertex)[5] * 65536.0f);
			if (Y[i] <= ymin) {
				ymin = Y[i];
				top = i;
			}
			vertex--;
		}
	}
	else {
		vertex = (int*) face;
		for (i = 0; i < 3; i++) {
			X[i] = (int) (((float*) *vertex)[4] * 65536.0f);
			Y[i] = (int) (((float*) *vertex)[5] * 65536.0f);
			if (Y[i] <= ymin) {
				ymin = Y[i];
				top = i;
			}
			vertex++;
		}
	}
	for (i = 0; i < 12; i += 4) {
		if (*(int*) ((char*) X + i) < 0 || *(int*) ((char*) X + i) > limit || *(int*) ((char*) Y + i) < 0 ||
			*(int*) ((char*) Y + i) > limit) {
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
		if (Y[PREV(top)] == ymin) {
			upper1 = PREV(top);
			lower1 = PREV(upper1);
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
	if (Y[lower1] - Y[upper1] <= 0) {
		goto exit_func;
	}
	LEFT(upper1, lower1);
	if (Y[lower2] - Y[upper2] <= 0) {
		goto exit_func;
	}
	RIGHT(upper2, lower2);
	source = depth <= 8;
	start = (ymin + 65535) >> 16;
	*(unsigned char*) 0xfb9268 = source;
	if (source) {
		*(unsigned char**) 0xfc2940 = *(unsigned char**) 0x1463590 + start * *(int*) 0x1463588;
		*(int*) 0xfe75ac = 1;
	}
	else {
		*(unsigned short**) 0xfe73b0 = *(unsigned short**) 0x1463590 + start * *(int*) 0x14661a0;
		*(int*) 0xfe75ac = 0xffff;
	}
	y1 = Y[lower1];
	y2 = Y[lower2];
	flip = y1 < y2;
	count = ((flip ? y1 + 65535 : y2 + 65535) >> 16) - start;
	d3_FillFlatTriangleRows(count);
	y1 = Y[lower1];
	y2 = Y[lower2];
	if (y1 == y2) {
		goto exit_func;
	}
	if (flip) {
		LEFT(lower1, lower2);
		count = ((y2 + 65535) >> 16) - ((y1 + 65535) >> 16);
	}
	else {
		RIGHT(lower2, lower1);
		count = ((y1 + 65535) >> 16) - ((y2 + 65535) >> 16);
	}
	d3_FillFlatTriangleRows(count);
exit_func:;
}
