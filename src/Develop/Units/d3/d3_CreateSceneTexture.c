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
	volatile char buf[256];
	volatile int memsetLen;
	int outIdx;
	int* p;
	unsigned char b;
	unsigned char c;
	unsigned char d;
	unsigned char e;
	int bpp;

	p = (int*) d3_AllocTextureSlot(colorKey, &outIdx);
	if (p == 0) {
		return 0;
	}
	memsetLen = 3 + 1;
	memset(p, 0, memsetLen);
	strncpy((char*) p, name, 0x3f);
	p[0x1d] = texSize;
	p[0x1e] = texSize;
	p[0x1b] = colorKey;
	p[0x13] = (texSize * texSize - 1) | (texSize - 1);
	b = ((unsigned char*) p)[0x6a];
	d = (b ^ frameDelay) & 0x1f;
	c = ((unsigned char*) p)[0x68] & 0xfc;
	p[0x11] = 0;
	p[0x18] = 0;
	d = d ^ b;
	b = mipFlag;
	p[0x19] = 0;
	c = c ^ (flagBit0 & 1);
	p[0x17] = 0;
	p[0x16] = 0;
	p[0x15] = 0;
	((unsigned char*) p)[0x6a] = d;
	((unsigned char*) p)[0x68] = c;
	if (b != 0 && *(int*) 0xfe79c4 == 0) {
		e = 0;
	}
	else {
		e = 1;
	}
	d = ((e << 2) ^ c) & 4;
	d = d ^ c;
	e = (noMipmaps == 0) << 3;
	e = (e ^ d) & 8;
	e = e ^ d;
	((unsigned char*) p)[0x68] = e;
	bpp = *(int*) 0xfe79e8 & 0xff;
	if ((e & 4) == 0) {
		bpp = *(int*) 0xfe79c0 & 0xff;
	}
	p[0x10] = 1;
	((unsigned char*) p)[0x7c] = bpp;
	((unsigned char*) p)[0x7d] = bpp;
	p[0x1c] = 0;
	p[0x14] = -1;
	b = *(unsigned char*) 0x633450;
	(*(int*) 0xfb91a8)++;
	if (b != 0) {
		((void (*)(int*, unsigned int, unsigned int)) 0x45f8c0)(p, fmtMode, palPtr);
		return p;
	}
	p[0x12] = ((int (*)(unsigned int, unsigned int, char*)) 0x45ff60)(palPtr, fmtMode, (char*) buf);
	p[0x11] = (int) m_alloc(p[0x1d] * p[0x1d], 0x5fd168);
	return p;
}
