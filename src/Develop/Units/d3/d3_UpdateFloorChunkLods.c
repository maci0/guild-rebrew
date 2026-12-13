/* ADDRESS: GOLD 0x004437f0 */
int d3_UpdateFloorChunkLods(void)
{
	unsigned int stk[9];
	unsigned char* base;
	unsigned char* chunk;
	unsigned char* chunk2;
	void* res;
	float* p;
	float* e;
	float s0;
	float s1;
	float s2;
	float y;
	float z;
	unsigned int k;
	unsigned char r;
	unsigned char lod;
	int mask;
	stk[2] = 0;
	((unsigned char*) stk)[3] = 0;
	stk[1] = 0;
	base = *(unsigned char**) &stk[10];
	stk[3] = 0;
	chunk = base + 0x130;
	do {
		stk[4] = 0;
		do {
			res = ((void*(__cdecl*) (void*, void*, int, int) ) 0x442b00)(base, chunk - 0x50, stk[4], stk[1]);
			r = ((unsigned char(__cdecl*)(void*, unsigned char*, unsigned char*)) 0x43969d)(res, chunk, chunk + 4);
			chunk[0x12] = r;
			if (r & 0x40) {
				chunk[0xe] = 0;
			}
			else {
				((float*) chunk)[0] = ((float*) chunk)[0] + *(float*) 0x5ebb18;
				chunk[0xe] = 1;
				((float*) chunk)[1] = ((float*) chunk)[1] + *(float*) 0x5ebb18;
				p = (float*) res;
				s0 = p[0];
				s1 = p[1];
				s2 = p[2];
				e = (float*) ((char*) p + 0x58);
				for (k = 7; k; k--) {
					s0 += e[-2];
					s1 += e[-1];
					s2 += e[0];
					e = (float*) ((char*) e + 0x50);
				}
				*(float*) &stk[7] = s2;
				s0 = s0 * 0.125f;
				*(float*) &stk[5] = s0;
				stk[2]++;
				y = s1 * 0.125f;
				z = *(float*) &stk[7] * 0.125f;
				*(float*) (chunk - 0x50) = *(float*) &stk[5];
				*(float*) (chunk - 0x4c) = y;
				*(float*) (chunk - 0x48) = z;
				*(float*) &stk[6] = z * z + y * y + *(float*) &stk[5] * *(float*) &stk[5];
				*(float*) (chunk - 4) = y;
				*(float*) &stk[3] += y;
			}
			chunk += 0x64;
			stk[4]++;
		} while (stk[4] < 8);
		stk[1]++;
	} while (stk[1] < 8);
	chunk2 = base + 0x13e;
	for (stk[1] = 0; stk[1] < 8; stk[1]++) {
		for (k = 0; k < 8; k++) {
			if (*chunk2 > 0) {
				lod = ((unsigned char(__cdecl*)(void*, void*, float, int)
				) 0x442a2f)(base, chunk2 - 0x5e, *(float*) &stk[3], stk[2]);
				*chunk2 = lod;
				if (lod > 0) {
					if (k > 0 && ((lod == 4 && chunk2[-0x64] == 1) || (lod == 1 && chunk2[-0x64] == 4))) {
						*chunk2 = 2;
					}
					if (stk[1] > 0 &&
						((*chunk2 == 4 && chunk2[-0x320] == 1) || (*chunk2 == 1 && chunk2[-0x320] == 4))) {
						*chunk2 = 2;
					}
					mask = 1 << (base[0x1c71] & 0xf);
					lod = *chunk2;
					*chunk2 = mask > lod ? mask : lod;
				}
			}
			if (*chunk2 != chunk2[1]) {
				((unsigned char*) stk)[3] = 1;
			}
			chunk2 += 0x64;
		}
	}
	return ((unsigned char*) stk)[3];
}
