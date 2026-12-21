#include <string.h>

void* d3_AllocTextureSlot(int c, int* out);

extern int d3_TextureCount;

/* ADDRESS: GOLDDE 0x004613b0 */
int* d3_CreateHardwareTexture(
	char* name,
	int texSize,
	int colorKey,
	unsigned char flagBit0,
	unsigned char frameDelay,
	char noMipmaps
)
{
	unsigned char bl;
	int outIdx;
	volatile int len;
	int* p;
	unsigned char dl;
	unsigned char al;

	p = d3_AllocTextureSlot(colorKey, &outIdx);
	outIdx = (int) p;
	if (p != 0 && *(unsigned char*) 0x633450 != 0) {
		len = 4;
		memset((char*) outIdx, 0, name != 0 ? len : len);
		bl = ((unsigned char*) p)[0x6a];
		strncpy((char*) p, name, 0x3f);
		p[0x13] = texSize * texSize - 1 | (texSize - 1);
		p[0x1d] = texSize;
		p[0x1e] = texSize;
		p[0x1b] = colorKey;
		dl = bl;
		bl = bl ^ frameDelay;
		al = ((unsigned char*) p)[0x68];
		al = al & 0xfc;
		p[0x11] = 0;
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
		p[0x1c] = 0;
		p[0x14] = -1;
		((char*) p)[0x7c] = *(unsigned char*) 0xfe79e8;
		d3_TextureCount = d3_TextureCount + 1;
		return p;
	}
	return 0;
}
