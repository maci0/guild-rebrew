#include "Develop/Units/d3/d3_floor_gold.h"
/* ADDRESS: GOLD 0x004437f0 */
int d3_UpdateFloorChunkLods(void)
{
	typedef int(__cdecl * F1)(char*, char*, int, int);
	typedef int(__cdecl * F2)(char*, char*, char*);
	typedef int(__cdecl * F3)(char*, char*, int, int);
	volatile int stackDummy;
	char* base;
	char* p;
	char* q;
	char* r;
	unsigned int i;
	unsigned int j;
	int count;
	unsigned char flag;
	float sum;
	float a;
	float b;
	float c;
	float t;
	float u;
	float v;
	float s0;
	float s1;
	float s2;
	int k;
	unsigned char al;
	int prev;
	stackDummy = 0;
	base = *(char**) ((char*) &stackDummy + 36);
	count = 0;
	sum = 0.0f;
	p = base + 0x130;
	for (i = 0; i < 8; i++) {
		j = 0;
		do {
			q = ((F1) 0x00442b00)(base, p - 0x50, j, i);
			al = ((F2) 0x0043a3a0)(q, p, p + 4);
			p[0x12] = (char) al;
			if ((al & 0x40) != 0) {
				p[0x0e] = 0;
			}
			else {
				*(float*) p += *(float*) 0x005ebb18;
				p[0x0e] = 1;
				*(float*) (p + 4) += *(float*) 0x005ebb18;
				q += 0x58;
				s0 = *(float*) (q - 0x58);
				s1 = *(float*) (q - 0x54);
				s2 = *(float*) (q - 0x50);
				for (k = 7; k != 0; k--) {
					s0 += *(float*) (q - 8);
					s1 += *(float*) (q - 4);
					s2 += *(float*) q;
					q += 0x50;
				}
				t = s2;
				a = s0 * 0.125f;
				count++;
				b = s1 * 0.125f;
				c = t * 0.125f;
				*(float*) (p - 0x50) = a;
				*(float*) (p - 0x4c) = b;
				*(float*) (p - 0x48) = c;
				u = c * c + b * b + a * a;
				v = u;
				*(float*) (p - 4) = v;
				sum += *(float*) (p - 4);
			}
			p += 0x64;
			j++;
		} while (j < 8);
	}
	flag = 0;
	p = base + 0x13e;
	for (i = 0; i < 8; i++) {
		j = 0;
		do {
			if ((unsigned char) p[0] > 0) {
				al = ((F3) 0x0043d030)(base, p - 0x5e, *(int*) &sum, count);
				p[0] = (char) al;
				if (al > 0) {
					if (j > 0) {
						if ((al == 4 && (unsigned char) p[-0x64] == 1) || (al == 1 && (unsigned char) p[-0x64] == 4)) {
							p[0] = 2;
						}
					}
					if (i > 0) {
						al = (unsigned char) p[0];
						if ((al == 4 && (unsigned char) p[-0x320] == 1) ||
							(al == 1 && (unsigned char) p[-0x320] == 4)) {
							p[0] = 2;
						}
					}
					prev = 1 << ((unsigned char) ((D3_FLOOR_GOLD*) base)->chunkRenderModeFlags & 0xf);
					if (prev <= (unsigned char) p[0]) {
						prev = (unsigned char) p[0];
					}
					p[0] = (char) prev;
				}
			}
			if ((unsigned char) p[0] != (unsigned char) p[1]) {
				flag = 1;
			}
			j++;
			p += 0x64;
		} while (j < 8);
	}
	return flag;
}
