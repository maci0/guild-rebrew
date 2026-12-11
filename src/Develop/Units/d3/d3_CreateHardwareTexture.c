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
	int* p;
	int outIdx;
	unsigned char b;
	unsigned char dl;
	unsigned char bl;
	unsigned char al;
	int ecx;
	int edx;

	p = d3_AllocTextureSlot(colorKey, &outIdx);
	if (p != 0 && *(unsigned char*) 0x633450 != 0) {
		memset(p, 0, 4);
		strncpy((char*) p, name, 0x3f);
		edx = texSize;
		p[0x1d] = edx;
		p[0x1e] = edx;
		edx = texSize * texSize - 1;
		edx = edx | (texSize - 1);
		p[0x13] = edx;
		p[0x1b] = colorKey;
		dl = ((unsigned char*) p)[0x6a];
		bl = dl;
		p[0x18] = frameDelay;
		al = ((unsigned char*) p)[0x68];
		al = al & 0xfc;
		p[0x11] = 0;
		bl = bl ^ dl;
		bl = bl & 0x1f;
		bl = bl ^ dl;
		dl = flagBit0;
		dl = dl & 1;
		al = al ^ dl;
		dl = noMipmaps;
		p[0x17] = 0;
		p[0x16] = 0;
		p[0x15] = 0;
		dl = dl ^ al;
		dl = dl & 8;
		dl = dl ^ al;
		((unsigned char*) p)[0x6a] = bl;
		((unsigned char*) p)[0x68] = dl;
		p[0x10] = 1;
		p[0x1c] = 0;
		p[0x14] = -1;
		((char*) p)[0x7c] = *(unsigned char*) 0xfe79e8;
		(*(int*) 0xfb91a8)++;
		return p;
	}
	return 0;
}
