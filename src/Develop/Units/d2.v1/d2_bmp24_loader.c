/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdio.h>
/* clang-format on */

typedef struct BmpInfo {
	int size;
	int width;
	int height;
	unsigned short planes;
	unsigned short bits;
	int compression;
	int image_size;
	int xppm;
	int yppm;
	int clr_used;
	int clr_important;
} BmpInfo;

extern char s_6750e8[];
/* clang-format off */
#include <stdlib.h>
#include <string.h>
/* clang-format on */

typedef struct TexDesc {
	int pad0;
	int w;
	int h;
	int pad0c[2];
	unsigned char bpp;
	char pad15[3];
	int rest[0x11];
} TexDesc;

extern int d2_MaxBmpTextureSize;

void* d2_CreateSurface(TexDesc* d, int fmt);
void d2_LockSurface(void* t);
void d2_LoadBmpToSurface(const char* name, void* t);
void d2_UnlockSurface(void* t);

/* ADDRESS: GOLD 0x00478970 */
/* ADDRESS: GOLDTL 0x00475830 */
/* ADDRESS: GOLDDETL 0x00468000 */
/* ADDRESS: GOLDDE 0x00478980 */
int d2_ReadBmp24Dimensions(const char* name)
{
	BmpInfo bi;
	FILE* f;

	f = fopen(name, s_6750e8);
	if (f) {
		fseek(f, 14, SEEK_SET);
		fread(&bi, 1, 0x28, f);
		fclose(f);
		if (bi.planes == 1 && bi.bits == 0x18 && bi.compression == 0) {
			return (bi.height << 16) | bi.width;
		}
		return -2;
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x00475c10 */
/* ADDRESS: GOLDDETL 0x00468290 */
void* d2_LoadBmp24Surface(const char* name)
{
	TexDesc d;
	int r;
	int w;
	int h;
	void* t;

	memset(&d, 0, sizeof(d));
	r = d2_ReadBmp24Dimensions(name);
	if (r < 0) {
		return 0;
	}
	w = r & 0xffff;
	h = r >> 16;
	if (h < 0) {
		h = abs(h);
	}
	d.w = w;
	d.h = h;
	d.bpp = 0x18;
	if (w <= d2_MaxBmpTextureSize && h <= d2_MaxBmpTextureSize) {
		t = d2_CreateSurface(&d, 2);
	}
	else {
		t = d2_CreateSurface(&d, 0x22);
	}
	if (!t) {
		return 0;
	}
	d2_LockSurface(t);
	d2_LoadBmpToSurface(name, t);
	d2_UnlockSurface(t);
	return t;
}
