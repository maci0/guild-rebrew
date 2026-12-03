#include <string.h>
#include "Develop/Units/d2.v1/rgb.h"

int __cdecl m_alloc(int size, char* tag);
void __cdecl m_FreeTracked(void* p);
extern RGB_COLOR g_100f1a0;
#if defined(REBREW_GOLD)
unsigned int __cdecl d3_PackSurfaceRgb(unsigned char r, unsigned char g, unsigned char b);
#define SHP_PACK_RGB d3_PackSurfaceRgb
#define SHP_TAG_TMP_ADDR 0x5fee00
#define SHP_TAG_OUT_ADDR 0x5fedb0
#define SHP_PITCH(p) ((unsigned short) (p))
#else
unsigned int __cdecl d2_PackColorForPixelFormat(int r, int g, unsigned char b);
#define SHP_PACK_RGB d2_PackColorForPixelFormat
#define SHP_KEY_RGB_ADDR 0x100f1a0
#define SHP_TAG_TMP_ADDR 0x67d9c0
#define SHP_TAG_OUT_ADDR 0x67d970
#define SHP_PITCH(p) (p)
#endif
void __cdecl shp_WriteFrameOffsets(const void* src, char* hdr);

/* Block-encodes the colour-keyed sprite rectangle found inside the plane at
 * a5 (stride a7, origin a1) and returns the packed block buffer. */
/* ADDRESS: GOLD 0x0047a7c0 */
/* ADDRESS: GOLDTL 0x00477e70 */
char* __cdecl shp_EncodeSpriteBlock(int a1, int a2, int width, int height, int a5, unsigned char a8, int a7)
{
	unsigned short minx;
	unsigned short maxx;
	unsigned short miny;
	unsigned short maxy;
	unsigned int color;
	int offs[865];
	char* b;
	char* block;
	char* g;
	char* p;
	char* q;
	char* out;
	int rowstride;
	int rb;
	int total;
	int bytes;
	int count;
	int i;
	int j;
	int runs;

	minx = width;
	miny = height;
	maxx = 0;
	maxy = 0;
	runs = 0;
	b = (char*) m_alloc((width * 8 + 4) * height + 0x32, (char*) SHP_TAG_TMP_ADDR);
	g = (char*) a5;
	p = (char*) (a5 + (a1 + a2 * SHP_PITCH(a7)) * 2);
	for (i = 0; i < height; i++) {
			q = p;
			for (j = 0; j < width; j++) {
				if (*(unsigned short*) q != 0) {
					if (j > maxx) {
						maxx = (unsigned short) j;
					}
					if (j < minx) {
						minx = (unsigned short) j;
					}
					if (i > maxy) {
						maxy = (unsigned short) i;
					}
					if (i < miny) {
						miny = (unsigned short) i;
					}
				}
				q += 2;
			}
		p += SHP_PITCH(a7) * 2;
	}
	if (maxx < minx) {
		minx = 0;
		miny = 0;
		maxx = 0;
		maxy = 0;
	} else if (maxy < miny) {
		minx = 0;
		maxx = 0;
		miny = 0;
		maxy = 0;
	}
	*(unsigned short*) (b + 4) = minx;
	*(unsigned short*) (b + 6) = (unsigned short) (maxx + 1);
	*(unsigned short*) (b + 8) = miny;
	*(unsigned short*) (b + 0xa) = (unsigned short) (maxy + 1);
	*(unsigned short*) (b + 0xe) = minx;
	*(unsigned short*) (b + 0x10) = miny;
	*(unsigned short*) (b + 0x12) = (unsigned short) (maxx + 1);
	*(unsigned short*) (b + 0x14) = (unsigned short) (maxy + 1);
	*(unsigned short*) (b + 0x16) = minx;
	*(unsigned short*) (b + 0x18) = miny;
	*(unsigned short*) (b + 0x1a) = maxx;
	*(unsigned short*) (b + 0x1c) = maxy;
	*(int*) b = 0x32;
#if defined(REBREW_GOLD)
	color = SHP_PACK_RGB(g_100f1a0.r, g_100f1a0.g, g_100f1a0.b);
#else
	color = SHP_PACK_RGB(*(unsigned char*) SHP_KEY_RGB_ADDR,
	                     *(unsigned short*) (SHP_KEY_RGB_ADDR + 1),
	                     *(unsigned char*) (SHP_KEY_RGB_ADDR + 2));
#endif
	g = (char*) a5;
	rowstride = a2 * SHP_PITCH(a7);
	if (*(unsigned short*) (b + 0xa) != 0) {
		for (i = 0; i < *(unsigned short*) (b + 0xa); i++) {
			bytes = *(int*) b;
			block = b + bytes;
			total = 0;
			*(int*) b = bytes + 4;
			offs[i] = (int) (block - b);
			q = b + *(int*) b;
			if (*(unsigned short*) (b + 6) != 0) {
				rb = rowstride + a1;
				for (j = 0; j < *(unsigned short*) (b + 6); j++) {
					q = b + *(int*) b;
					*(int*) q = 0;
					*(int*) (q + 4) = 0;
					while (j < *(unsigned short*) (b + 6)
					       && *(unsigned short*) (g + (rb + j) * 2) == (unsigned short) color) {
						(*(int*) q)++;
						j++;
					}
					*(int*) q = *(int*) q * 2;
					while ((unsigned int) (j + *(int*) (q + 4)) < *(unsigned short*) (b + 6)
					       && *(unsigned short*) (g + (rb + j + *(int*) (q + 4)) * 2) != (unsigned short) color) {
						(*(int*) (q + 4))++;
					}
					memcpy(q + 8, g + (rb + j) * 2, *(int*) (q + 4) * 2);
					count = *(int*) (q + 4);
					if (count != 0) {
						j--;
					}
					*(int*) (b + 0x2e) = *(int*) (b + 0x2e) + count;
					*(int*) b = *(int*) b + *(int*) (q + 4) * 2 + 8;
					runs++;
					total++;
					j = j + count;
				}
			}
			*(int*) block = total;
			rowstride = rowstride + SHP_PITCH(a7);
		}
	}
	bytes = *(int*) b;
	*(int*) (b + 0x2a) = bytes;
	*(int*) b = bytes + *(unsigned short*) (b + 0xa) * 4;
	shp_WriteFrameOffsets(&offs[0], b);
	*(int*) (b + 0x26) = runs;
	b[0xd] = a8;
	out = (char*) m_alloc(*(int*) b, (char*) SHP_TAG_OUT_ADDR);
	q = out;
	p = b;
	memcpy(q, p, *(int*) b);
	m_FreeTracked(b);
	return out;
}
