/* ADDRESS: GOLD 0x004437f0 */
int d3_UpdateFloorChunkLods(void)
{
	typedef char*(__cdecl * FN1)(int, char*, int, int);
	typedef int(__cdecl * FN2)(char*, char*, char*);
	typedef unsigned char(__cdecl * FN3)(int, char*, int, int);
	volatile int stk[12];
	char* base;
	char* p;
	char* res;
	char* arr;
	float* f;
	float s0;
	float s1;
	float s2;
	float a;
	float b;
	float c;
	float len2;
	float total;
	unsigned int i;
	unsigned int j;
	int k;
	unsigned char changed;
	unsigned char lod;
	unsigned char limlod;
	int lim;
	total = 0.0f;
	stk[3] = 0;
	stk[2] = 0;
	stk[1] = 0;
	stk[0] = 0;
	base = (char*) stk[11];
	p = base + 0x130;
	i = 0;
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			res = ((FN1) 0x442aff)(base, p - 0x50, j, i);
			arr = res + 0x58;
			*(unsigned char*) (p + 0x12) = (unsigned char) ((FN2) 0x439e9c)(res, p, p + 4);
			if (*(unsigned char*) (p + 0x12) & 0x40) {
				*(unsigned char*) (p + 0xe) = 0;
			}
			else {
				*(unsigned char*) (p + 0xe) = 1;
				*(float*) p = *(float*) p + *(float*) 0x5ebb18;
				*(float*) (p + 4) = *(float*) (p + 4) + *(float*) 0x5ebb18;
				f = (float*) arr;
				s0 = f[-0x16];
				s1 = f[-0x15];
				s2 = f[-0x14];
				for (k = 7; k; k--) {
					s0 = s0 + f[-2];
					s1 = s1 + f[-1];
					s2 = s2 + f[0];
					f += 0x14;
				}
				a = s0 * *(float*) 0x5ec528;
				b = s1 * *(float*) 0x5ec528;
				c = s2 * *(float*) 0x5ec528;
				*(float*) (p - 0x50) = a;
				*(float*) (p - 0x4c) = b;
				*(float*) (p - 0x48) = c;
				len2 = a * a;
				len2 = len2 + b * b;
				len2 = len2 + c * c;
				*(float*) (p - 4) = (float) len2;
				total = total + *(float*) (p - 4);
			}
			p += 0x64;
		}
	}
	changed = 0;
	p = base + 0x13e;
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			if (*(unsigned char*) p > 0) {
				*(unsigned char*) p = ((FN3) 0x43a0e0)(base, p - 0x5e, *(int*) &total, i);
				if (*(unsigned char*) p > 0) {
					lod = *(unsigned char*) p;
					if (j && ((lod == 4 && *(unsigned char*) (p - 0x64) == 1) ||
							  (lod == 1 && *(unsigned char*) (p - 0x64) == 4))) {
						*(unsigned char*) p = 2;
					}
					if (i && ((lod == 4 && *(unsigned char*) (p - 0x320) == 1) ||
							  (lod == 1 && *(unsigned char*) (p - 0x320) == 4))) {
						*(unsigned char*) p = 2;
					}
					limlod = *(unsigned char*) (base + 0x1c71) & 0xf;
					lim = 1 << limlod;
					if (lim <= *(unsigned char*) p) {
						lim = *(unsigned char*) p;
					}
					*(unsigned char*) p = (unsigned char) lim;
				}
			}
			if (*(unsigned char*) (p + 1) != *(unsigned char*) p) {
				changed = 1;
			}
			p += 0x64;
		}
	}
	return changed;
}
