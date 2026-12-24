/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if !defined(REBREW_GOLD)
static const double dbl_0_59 = 0.59;
#endif
typedef struct Block {
	char pad_000[0x0a];
	unsigned short row_count;
} Block;

typedef struct Surf16 {
	char pad_000[0x10];
	int pitch;
	char pad_014[0x1c - 0x14];
	unsigned short* bits;
} Surf16;

#if defined(REBREW_GOLD)
void gfx_UnpackPixelRgb(int, unsigned char*, unsigned char*, unsigned char*);
unsigned int d2_PackColorForPixelFormat(unsigned char, unsigned char, unsigned char);
#else
void gfx_UnpackPixelRgb(int, unsigned char*, unsigned char*, unsigned char*);
short d2_PackColorForPixelFormat(unsigned char, unsigned char, unsigned char);
#endif

/* ADDRESS: GOLD 0x0047b8f0 */
/* ADDRESS: GOLDTL 0x00478d50 */
/* ADDRESS: GOLDDE 0x0047b900 */
/* The rows start at 0x32: a segment count, then per segment the byte offset
   to skip, the pixel count and the pixels. */
void d2_DrawGrayscaleRleSprite(int x, int y, Surf16* s, Block* b)
{
	unsigned short* base;
	unsigned short* p;
	unsigned short* px;
	unsigned char* seg;
	unsigned int* line;
	unsigned char cb, cg, cr;
	unsigned char v;
	int i;
	unsigned int j;
	unsigned int k;

	seg = (unsigned char*) b + 0x36;
	line = (unsigned int*) ((unsigned char*) b + 0x32);
	base = s->bits + (y * s->pitch + x);
	for (i = 0; i < b->row_count; i++) {
		p = base;
		for (j = 0; j < *line; j++) {
			px = (unsigned short*) (seg + 8);
			p += *(unsigned int*) seg >> 1;
			for (k = 0; k < *(unsigned int*) (seg + 4); k++) {
				gfx_UnpackPixelRgb(*px, &cb, &cg, &cr);
#if defined(REBREW_GOLD)
				v = ((float) cr + (float) cb) * 0.2f + (float) cg * 0.59f;
#else
				v = ((double) cr + (double) cb) * 0.2 + (double) cg * dbl_0_59;
#endif
				*p = d2_PackColorForPixelFormat(v, v, v);
				px++;
				p++;
			}
			seg += *(unsigned int*) (seg + 4) * 2 + 8;
		}
		base += s->pitch;
		line = (unsigned int*) seg;
		seg += 4;
	}
}
