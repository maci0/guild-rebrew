#include <string.h>

void* d3_AllocTextureSlot(int c, int* out);
void* m_alloc(int, int);

extern void d3_AcquireCachedSurface();
extern int d3_AllocateTexturePalette();
/* ADDRESS: GOLDDE 0x00461230 */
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
	volatile char* outIdx;
	volatile int n;
	unsigned char b;
	unsigned char c;
	unsigned char d;
	unsigned char f;
	int g;
	unsigned char e;
	int bpp;
	char buf[256];

	p = (int*) d3_AllocTextureSlot(colorKey, (int*) &outIdx);
	outIdx = (char*) p;
	if (p == 0) {
		return 0;
	}
	{
		n = 4;
		memset((void*) outIdx, 0, n);
		strncpy((char*) p, name, 0x3f);
		p[0x1e] = texSize;
		p[0x1d] = texSize;
		p[0x1b] = colorKey;
		p[0x13] = (texSize * texSize - 1) | (texSize - 1);
		d = ((unsigned char*) p)[0x6a];
		c = ((unsigned char*) p)[0x68] & 0xfc;
		p[0x11] = 0;
		d = (d ^ frameDelay) & 0x1f;
		p[0x18] = 0;
		d ^= ((unsigned char*) p)[0x6a];
		b = c ^ (flagBit0 & 1);
		p[0x19] = 0;
		p[0x17] = 0;
		p[0x16] = 0;
		p[0x15] = 0;
		((unsigned char*) p)[0x6a] = d;
		((unsigned char*) p)[0x68] = b;
		g = (mipFlag != 0 && *(int*) 0xfe79c4 == 0) ? 0 : 1;
		f = (unsigned char) ((g << 2) ^ c);
		f &= 4;
		f ^= c;
		e = (unsigned char) (((noMipmaps == 0) << 3) ^ f);
		e &= 8;
		e ^= f;
		((unsigned char*) p)[0x68] = e;
		bpp = (e & 4) ? *(int*) 0xfe79e8 : *(int*) 0xfe79c0;
		bpp &= 0xff;
		p[0x10] = 1;
		((char*) p)[0x7c] = (char) bpp;
		((char*) p)[0x7d] = (char) bpp;
		p[0x1c] = 0;
		p[0x14] = -1;
		b = *(unsigned char*) 0x633450;
		(*(int*) 0xfb91a8)++;
		if (b != 0) {
			((void (*)(int*, unsigned int, unsigned int)) d3_AcquireCachedSurface)(p, fmtMode, palPtr);
			return (int) p;
		}
		p[0x12] = ((int (*)(unsigned int, unsigned int, char*)) d3_AllocateTexturePalette)(palPtr, fmtMode, buf);
		p[0x11] = (int) m_alloc(p[0x1d] * p[0x1d], 0x5fd168);
		return (int) p;
	}
	return 0;
}
