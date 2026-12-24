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

typedef struct RgbPixel {
	unsigned char b;
	unsigned char g;
	unsigned char r;
} RgbPixel;
/* SIZE 0x3 */

/* ADDRESS: GOLDTL 0x00475a00 */
/* ADDRESS: GOLDDETL 0x00468080 */
int d2_LoadBmpToSurface(char* name, void* sArg)
{
	Surface* s = (Surface*) sArg;
	FILE* f;
	unsigned char t;
	int x;
	int y;
	int i;
	int align;
	int rev;
	unsigned char* d;
	unsigned char* p;
	unsigned char* buf;
	RgbPixel* q;
	BmpInfo bi;

	f = fopen(name, "rb");
	if (f != 0) {
		fseek(f, 0xe, SEEK_SET);
		fread(&bi, 1, 0x28, f);
		fseek(f, bi.clr_used * 4 + 0x36, SEEK_SET);
		if (bi.compression == 0 && bi.planes == 1 && bi.bits == 0x18) {
			rev = bi.height >= 0;
			bi.height = abs(bi.height);
			buf = (unsigned char*) m_alloc(abs(bi.height) * bi.width * 3, "tmp");
			align = bi.width * 3;
			i = 0;
			if (bi.height > 0) {
				do {
					if (!rev) {
						fread(buf + i * (bi.width * 3), 1, bi.width * 3, f);
					}
					else {
						fread(buf + (bi.height - i - 1) * (bi.width * 3), 1, bi.width * 3, f);
					}
					if (align & 3) {
						fseek(f, 4 - (align & 3), SEEK_CUR);
					}
				} while (++i < bi.height);
			}
			fclose(f);
			i = 0;
			if (bi.width * bi.height > 0) {
				p = buf + 2;
				do {
					t = p[-2];
					p[-2] = p[0];
					p[0] = t;
					i++;
					p += 3;
				} while (i < bi.width * bi.height);
			}
			if (s->fmt == 0x15 || s->fmt == 0x16) {
				for (y = 0; y < bi.height; y++) {
					for (x = 0; x < bi.width; x++) {
						q = (RgbPixel*) buf + y * bi.width + x;
						p = buf + (y * bi.width + x) * 3;
						d = (unsigned char*) (s->pixels + s->pitch * y + x);
						if (q->r + p[1] + p[0] == 0) {
							d[3] = 0;
						}
						else {
							d[3] = 0xff;
						}
						d[2] = q->b;
						d[1] = q->g;
						d[0] = q->r;
					}
				}
			}
			m_FreeTracked(buf);
			return 1;
		}
		fclose(f);
		return 1;
	}
	return 0;
}
