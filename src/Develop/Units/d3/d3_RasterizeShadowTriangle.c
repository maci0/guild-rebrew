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
	int top, ymin, limit, i, source, reverse, t1, t2;
	int upper1, lower1, upper2, lower2, y1, y2, start, flip, count;

	v0 = ((float**) face)[0];
	v1 = ((float**) face)[1];
	v2 = ((float**) face)[2];
	ymin = size << 16;
	limit = (size << 16) - 1;
	reverse = (v0[5] - v1[5]) * (v0[4] - v2[4]) > (v0[5] - v2[5]) * (v0[4] - v1[4]);
	if (reverse) {
		vertex = v2;
		if ((face[0x26] & 4) == 0) {
			goto exit_func;
		}
		i = 0;
		do {
			X[i] = (int) (vertex[4] * 65536.0f);
			Y[i] = (int) (vertex[5] * 65536.0f);
			if (Y[i] > ymin) {
				ymin = Y[i];
				top = i;
			}
			vertex = (float*) ((char*) vertex - 0);
			vertex = ((float**) face)[2 - i - 1];
			i = i + 1;
		} while (i < 3);
	}
	else {
		vertex = v0;
		i = 0;
		do {
			X[i] = (int) (vertex[4] * 65536.0f);
			Y[i] = (int) (vertex[5] * 65536.0f);
			vertex = ((float**) face)[i + 1];
			if (Y[i] > ymin) {
				ymin = Y[i];
				top = i;
			}
			i = i + 1;
		} while (i < 3);
	}
	for (i = 0; i < 12; i += 4) {
		if (((int*) X)[i / 4] < 0 || ((int*) X)[i / 4] > limit || ((int*) Y)[i / 4] < 0 || ((int*) Y)[i / 4] > limit) {
			goto exit_func;
		}
	}
	t1 = ((int*) 0x5eba80)[top * 2];
	if (Y[t1] == ymin) {
		lower1 = ((int*) 0x5eba80)[top * 2 + 1];
		upper1 = top;
		lower2 = t1;
		upper2 = ((int*) 0x5eba80)[upper1 * 2];
	}
	else {
		t2 = ((int*) 0x5eba80)[top * 2 + 1];
		if (Y[t2] == ymin) {
			lower1 = ((int*) 0x5eba80)[t1 * 2 + 1];
			upper1 = t2;
			lower2 = t2;
			upper2 = ((int*) 0x5eba80)[upper1 * 2];
		}
		else {
			lower1 = t2;
			upper1 = top;
			lower2 = t1;
			upper2 = top;
		}
	}
	if (Y[lower1] - Y[upper1] <= 0) {
		goto exit_func;
	}
	LEFT(upper1, lower1);
	if (Y[upper2] - Y[lower2] <= 0) {
		goto exit_func;
	}
	RIGHT(lower2, upper2);
	start = (ymin + 65535) >> 16;
	*(unsigned char*) 0xfb9268 = depth <= 8;
	if (depth <= 8) {
		*(int*) 0xfe75ac = 1;
		*(unsigned char**) 0xfc2940 = *(unsigned char**) 0x1463590 + start * *(int*) 0x1463588;
	}
	else {
		*(int*) 0xfe75ac = 0xffff;
		*(unsigned short**) 0xfe73b0 = *(unsigned short**) 0x1463590 + start * *(int*) 0x14661a0;
	}
	y1 = Y[lower1];
	y2 = Y[lower2];
	flip = y1 < y2;
	if (flip) {
		count = ((y1 + 65535) >> 16) - start;
	}
	else {
		count = ((y2 + 65535) >> 16) - start;
	}
	d3_FillFlatTriangleRows(count);
	if (Y[lower1] == Y[lower2]) {
		goto exit_func;
	}
	if (flip) {
		LEFT(lower1, lower2);
		count = ((Y[lower2] + 65535) >> 16) - ((Y[lower1] + 65535) >> 16);
	}
	else {
		RIGHT(lower2, lower1);
		count = ((Y[lower1] + 65535) >> 16) - ((Y[lower2] + 65535) >> 16);
	}
	d3_FillFlatTriangleRows(count);
exit_func:;
}
