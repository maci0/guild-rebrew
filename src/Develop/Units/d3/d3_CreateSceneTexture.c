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
	int outIdx;
	volatile int n;
	char buf[256];
	int* p;
	unsigned char e;
	unsigned char d;
	unsigned char c;
	unsigned char b;
	int bpp;
	int t;

	n = 4;
	p = (int*) d3_AllocTextureSlot(colorKey, &outIdx);
	if (!p) {
		return 0;
	}
	memset((char*) p, 0, n);
	strncpy((char*) p, name, 0x3f);
	p[0x1d] = texSize;
	p[0x1e] = texSize;
	p[0x1b] = colorKey;
	p[0x13] = (texSize * texSize - 1) | (texSize - 1);
	p[0x11] = 0;
	p[0x18] = 0;
	p[0x19] = 0;
	p[0x17] = 0;
	p[0x16] = 0;
	p[0x15] = 0;
	e = ((unsigned char*) p)[0x6a];
	d = e ^ frameDelay;
	c = ((unsigned char*) p)[0x68] & 0xfc;
	d = d & 0x1f;
	d = d ^ e;
	b = c ^ (flagBit0 & 1);
	((unsigned char*) p)[0x6a] = d;
	((unsigned char*) p)[0x68] = b;
	if (mipFlag != 0 && *(unsigned int*) 0xfe79c4 == 0) {
		t = 0;
	}
	else {
		t = 1;
	}
	d = t << 2;
	d = d ^ b;
	d = d & 4;
	d = d ^ b;
	e = noMipmaps;
	e = (e == 0) << 3;
	e = e ^ d;
	e = e & 8;
	e = e ^ d;
	((unsigned char*) p)[0x68] = e;
	bpp = *(unsigned int*) 0xfe79e8;
	if ((e & 4) == 0) {
		bpp = *(unsigned int*) 0xfe79c0;
	}
	bpp = bpp & 0xff;
	p[0x10] = 1;
	((char*) p)[0x7c] = bpp;
	((char*) p)[0x7d] = bpp;
	p[0x1c] = 0;
	p[0x14] = -1;
	b = *(unsigned char*) 0x633450;
	(*(int*) 0xfb91a8)++;
	if (b != 0) {
		((void (*)(int*, unsigned int, unsigned int)) 0x45f8c0)(p, fmtMode, palPtr);
		return (int) p;
	}
	p[0x12] = ((int (*)(unsigned int, unsigned int, char*)) 0x45ff60)(palPtr, fmtMode, buf);
	bpp = p[0x1d];
	p[0x11] = (int) m_alloc(bpp * bpp, 0x5fd168);
	return (int) p;
}
