#include <string.h>

void* d3_AllocTextureSlot(int c, int* out);
void* m_alloc(int, int);

int d3_CreateSceneTexture(
	char* name,
	int texSize,
	char mipFlag,
	int colorKey,
	unsigned char flagBit0,
	unsigned char frameDelay,
	unsigned int fmtMode,
	unsigned int palPtr,
	char noMipmaps
)
{
	int* p;
	int outIdx;
	unsigned char b;
	unsigned char c;
	unsigned char d;
	unsigned char e;
	unsigned char bpp;
	char buf[256];

	p = (int*) d3_AllocTextureSlot(colorKey, &outIdx);
	if (p == 0) {
		return 0;
	}
	memset(p, 0, 4);
	strncpy((char*) p, name, 0x3f);
	p[0x1d] = texSize;
	p[0x1e] = texSize;
	p[0x1b] = colorKey;
	p[0x13] = (texSize * texSize - 1) | (texSize - 1);
	p[0x11] = 0;
	p[0x18] = 0;
	p[0x19] = 0;
	c = (((unsigned char*) p)[0x68] & 0xfc);
	d = (((unsigned char*) p)[0x6a] ^ frameDelay) & 0x1f;
	d = d ^ ((unsigned char*) p)[0x6a];
	e = flagBit0 & 1;
	b = c ^ e;
	((unsigned char*) p)[0x6a] = d;
	((unsigned char*) p)[0x68] = b;
	if (mipFlag != 0 && *(unsigned char*) 0xfe79c4 == 0) {
		e = 0;
	}
	else {
		e = 1;
	}
	d = (e << 2) ^ b;
	d = d & 4;
	d = d ^ b;
	e = (noMipmaps == 0) << 3;
	e = e ^ d;
	e = e & 8;
	e = e ^ d;
	((unsigned char*) p)[0x68] = e;
	bpp = *(unsigned char*) 0xfe79e8;
	if ((e & 4) != 0) {
		goto L_bpp;
	}
	bpp = *(unsigned char*) 0xfe79c0;
L_bpp:
	p[0x10] = 1;
	((char*) p)[0x7c] = bpp;
	((char*) p)[0x7d] = bpp;
	p[0x1c] = 0;
	p[0x14] = -1;
	(*(int*) 0xfb91a8)++;
	if (*(unsigned char*) 0x633450 != 0) {
		((void (*)(int*, unsigned int, unsigned int)) 0x45f8c0)(p, fmtMode, palPtr);
		return (int) p;
	}
	p[0x12] = ((int (*)(unsigned int, unsigned int, char*)) 0x45ff60)(palPtr, fmtMode, buf);
	p[0x11] = (int) m_alloc(p[0x1d] * p[0x1d], 0x5fd168);
	return (int) p;
}
