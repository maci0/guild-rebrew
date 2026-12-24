#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <stdlib.h>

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
/* SIZE 0x28 */

typedef struct Surface {
	char pad0[0x10];
	int pitch;
	char pad14[8];
	unsigned int* pixels;
	char pad20[8];
	int fmt;
} Surface;

/* ADDRESS: GOLDTL 0x00475a00 */
/* ADDRESS: GOLDDETL 0x00468080 */
int d2_LoadBmpToSurface(char* name, Surface* s)
{
	BmpInfo bi;
	unsigned char* buf;
	unsigned char* p;
	unsigned char* d;
	int h;
	int rev;
	int align;
	int row;
	int i;
	int y;
	int x;
	int b;
	int g;
	int r;
	unsigned char t;
	void* f;

	f = fopen(name, "rb");
	if (f != 0) {
		fseek(f, 0xe, 0);
		fread(&bi, 1, 0x28, f);
		fseek(f, bi.clr_used * 4 + 0x36, 0);
		if (bi.compression == 0) {
			if (bi.planes == 1 && bi.bits == 0x18) {
				h = bi.height;
				rev = h >= 0;
				bi.height = abs(h);
				buf = (unsigned char*) m_alloc(abs(bi.height) * bi.width * 3, "tmp");
				h = 0;
				if (bi.height > 0) {
					align = (bi.width * 3) & 3;
					do {
						if (!rev) {
							fread(buf + h * (bi.width * 3), 1, (bi.width * 3), f);
						}
						else {
							fread(buf + ((bi.height - h) - 1) * (bi.width * 3), 1, (bi.width * 3), f);
						}
						if (align != 0) {
							fseek(f, 4 - align, 1);
						}
					} while (++h < bi.height);
				}
				fclose(f);
				h = 0;
				if (bi.width * bi.height > 0) {
					p = buf + 2;
					do {
						t = p[-2];
						p[-2] = p[0];
						p[0] = t;
						h++;
						p += 3;
					} while (h < bi.width * bi.height);
				}
				if (s->fmt == 0x15 || s->fmt == 0x16) {
					for (y = 0; y < bi.height; y++) {
						for (x = 0; x < bi.width; x++) {
							p = buf + (y * bi.width + x) * 3;
							b = p[0];
							g = p[1];
							r = p[2];
							d = (unsigned char*) (s->pixels + s->pitch * y + x);
							if (b + g + r == 0) {
								d[3] = 0;
							}
							else {
								d[3] = 0xff;
							}
							d[2] = p[0];
							d[1] = p[1];
							d[0] = p[2];
						}
					}
				}
				m_FreeTracked(buf);
				return 1;
			}
		}
		fclose(f);
		return 1;
	}
	return 0;
}
