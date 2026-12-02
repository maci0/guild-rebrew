#include <string.h>

void* __cdecl d3_AllocTextureSlot(int c, int* out);

int* __cdecl d3_CreateHardwareTexture(char* name, int texSize, int colorKey, unsigned char flagBit0, unsigned char frameDelay, char noMipmaps)
{
	int* p;
	int outIdx;
	unsigned char b;

	p = (int*) d3_AllocTextureSlot(colorKey, &outIdx);
	if (p != 0 && *(unsigned char*) 0x633450 != 0) {
		memset(p, 0, 4);
		strncpy((char*) p, name, 0x3f);
		p[0x1d] = texSize;
		p[0x1e] = texSize;
		p[0x13] = (texSize * texSize - 1) | (texSize - 1);
		p[0x1b] = colorKey;
		p[0x11] = 0;
		p[0x18] = 0;
		p[0x19] = 0;
		b = (unsigned char) (((((unsigned char*) p)[0x68] & 0xfc) ^ (flagBit0 & 1)) | 4);
		p[0x17] = 0;
		p[0x16] = 0;
		p[0x15] = 0;
		((unsigned char*) p)[0x6a] = (unsigned char) (((((unsigned char*) p)[0x6a] ^ frameDelay) & 0x1f) ^ ((unsigned char*) p)[0x6a]);
		((unsigned char*) p)[0x68] = (unsigned char) (((((noMipmaps == 0) << 3) ^ b) & 8) ^ b);
		p[0x10] = 1;
		p[0x1c] = 0;
		p[0x14] = -1;
		((char*) p)[0x7c] = (char) *(unsigned char*) 0xfe79e8;
		(*(int*) 0xfb91a8)++;
		return p;
	}
	return 0;
}
