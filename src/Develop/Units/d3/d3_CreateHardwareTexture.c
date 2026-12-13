#include <string.h>

void* d3_AllocTextureSlot(int c, int* out);

int* d3_CreateHardwareTexture(
	char* name,
	int texSize,
	int colorKey,
	unsigned char flagBit0,
	unsigned char frameDelay,
	char noMipmaps
)
{
	int outIdx;
	volatile int len;
	int* p;
	unsigned char* q;
	unsigned char dl;
	unsigned char bl;
	unsigned char al;

	p = d3_AllocTextureSlot(colorKey, &outIdx);
	if (p != 0) {
		if (*(unsigned char*) 0x633450 != 0) {
			len = 4;
			q = (unsigned char*) p;
			memset(q, 0, len);
			bl = ((unsigned char*) p)[0x6a];
			strncpy((char*) p, name, 0x3f);
			p[0x11] = 0;
			p[0x13] = texSize * texSize - 1 | (texSize - 1);
			p[0x1d] = texSize;
			p[0x1e] = texSize;
			p[0x1b] = colorKey;
			dl = ((unsigned char*) p)[0x6a];
			bl = bl ^ frameDelay;
			al = ((unsigned char*) p)[0x68];
			al = al & 0xfc;
			bl = bl & 0x1f;
			p[0x18] = 0;
			bl = bl ^ dl;
			dl = flagBit0;
			dl = dl & 1;
			p[0x19] = 0;
			al = al ^ dl;
			dl = noMipmaps;
			al = al | 4;
			dl = (dl == 0);
			dl = dl << 3;
			dl = dl ^ al;
			p[0x17] = 0;
			dl = dl & 8;
			p[0x16] = 0;
			dl = dl ^ al;
			p[0x15] = 0;
			((unsigned char*) p)[0x6a] = bl;
			((unsigned char*) p)[0x68] = dl;
			p[0x10] = 1;
			((char*) p)[0x7c] = *(unsigned char*) 0xfe79e8;
			p[0x14] = -1;
			p[0x1c] = 0;
			(*(int*) 0xfb91a8)++;
			return p;
		}
	}
	return 0;
}
