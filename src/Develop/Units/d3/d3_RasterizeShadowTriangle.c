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
	float *v0, *v1, *v2, *vertex;
	int top, ymin, limit, i, t1, t2;
	int upper1, lower1, upper2, lower2, start, flip, count;
	unsigned char is8;

	v2 = ((float**) face)[2];
	v1 = ((float**) face)[1];
	v0 = ((float**) face)[0];
	ymin = size << 16;
	limit = size << 16;
	if ((v0[5] - v2[5]) * (v0[4] - v1[4]) > (v0[5] - v1[5]) * (v0[4] - v2[4])) {
		if ((face[0x26] & 4) == 0) {
			return;
		}
		top = 0;
		for (i = 0; i < 3; i++) {
			vertex = ((float**) face)[2 - i];
			((int*) 0xfc50d0)[i] = (int) (vertex[4] * 65536.0f);
			((int*) 0xfc50e0)[i] = (int) (vertex[5] * 65536.0f);
			if (((int*) 0xfc50e0)[i] <= ymin) {
				ymin = ((int*) 0xfc50e0)[i];
				top = i;
			}
		}
	}
	else {
		top = 0;
		for (i = 0; i < 3; i++) {
			vertex = ((float**) face)[i];
			((int*) 0xfc50d0)[i] = (int) (vertex[4] * 65536.0f);
			((int*) 0xfc50e0)[i] = (int) (vertex[5] * 65536.0f);
			if (((int*) 0xfc50e0)[i] <= ymin) {
				ymin = ((int*) 0xfc50e0)[i];
				top = i;
			}
		}
	}
	for (i = 0; i < 3; i++) {
		if (((int*) 0xfc50d0)[i] < 0 || ((int*) 0xfc50d0)[i] > limit - 1 || ((int*) 0xfc50e0)[i] < 0 ||
			((int*) 0xfc50e0)[i] > limit - 1) {
			return;
		}
	}
	t1 = ((int*) 0x5eba80)[top * 2];
	if (((int*) 0xfc50e0)[t1] == ymin) {
		lower1 = ((int*) 0x5eba80)[top * 2 + 1];
		upper1 = top;
		upper2 = t1;
		lower2 = ((int*) 0x5eba80)[t1 * 2];
	}
	else {
		t2 = ((int*) 0x5eba80)[top * 2 + 1];
		if (((int*) 0xfc50e0)[t2] == ymin) {
			lower1 = ((int*) 0x5eba80)[t2 * 2 + 1];
			upper1 = t2;
			upper2 = top;
			lower2 = t1;
		}
		else {
			upper1 = top;
			lower1 = t2;
			upper2 = top;
			lower2 = t1;
		}
	}
	if (((int*) 0xfc50e0)[lower1] - ((int*) 0xfc50e0)[upper1] <= 0) {
		return;
	}
	((void (*)(int, int)) 0x45a660)(upper1, lower1);
	if (((int*) 0xfc50e0)[lower2] - ((int*) 0xfc50e0)[upper2] <= 0) {
		return;
	}
	((void (*)(int, int)) 0x459d70)(upper2, lower2);
	start = (ymin + 65535) >> 16;
	is8 = depth <= 8;
	*(unsigned char*) 0xfb9268 = is8;
	if (is8) {
		*(int*) 0xfe75ac = 1;
		*(unsigned char**) 0xfc2940 = *(unsigned char**) 0x1463590 + start * *(int*) 0x1463588;
	}
	else {
		*(int*) 0xfe75ac = 0xffff;
		*(unsigned short**) 0xfe73b0 = *(unsigned short**) 0x1463590 + start * *(int*) 0x14661a0;
	}
	flip = ((int*) 0xfc50e0)[lower1] < ((int*) 0xfc50e0)[lower2];
	if (flip) {
		count = (((int*) 0xfc50e0)[lower1] + 65535) >> 16;
		count = count - start;
	}
	else {
		count = (((int*) 0xfc50e0)[lower2] + 65535) >> 16;
		count = count - start;
	}
	d3_FillFlatTriangleRows(count);
	if (((int*) 0xfc50e0)[lower1] == ((int*) 0xfc50e0)[lower2]) {
		return;
	}
	if (flip) {
		((void (*)(int, int)) 0x45a660)(lower1, lower2);
		count = (((int*) 0xfc50e0)[lower2] + 65535) >> 16;
		count = count - (((int*) 0xfc50e0)[lower1] + 65535) >> 16;
	}
	else {
		((void (*)(int, int)) 0x459d70)(lower2, lower1);
		count = (((int*) 0xfc50e0)[lower1] + 65535) >> 16;
		count = count - (((int*) 0xfc50e0)[lower2] + 65535) >> 16;
	}
	d3_FillFlatTriangleRows(count);
}
