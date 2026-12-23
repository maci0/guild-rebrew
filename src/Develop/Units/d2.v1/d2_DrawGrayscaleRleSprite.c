/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if !defined(REBREW_GOLD)
static const double dbl_0_59 = 0.59;
#endif
typedef struct Seg {
	unsigned int offset;
	unsigned int count;
} Seg;

typedef struct Row {
	unsigned int seg_count;
	Seg segs[1];
} Row;

typedef struct Block {
	char pad_000[0x0a];
	unsigned short row_count;
	char pad_00c[0x32 - 0x0c];
	Row rows[1];
} Block;

typedef struct Surf16 {
	char pad_000[0x10];
	int pitch;
	char pad_014[0x1c - 0x14];
	unsigned short* bits;
} Surf16;

#if defined(REBREW_GOLD)
void gfx_UnpackPixelRgb(int, unsigned char*, unsigned char*, unsigned char*);
unsigned int d2_PackColorForPixelFormat(unsigned int, unsigned int, unsigned int);
#else
void gfx_UnpackPixelRgb(int, unsigned char*, unsigned char*, unsigned char*);
short d2_PackColorForPixelFormat(int, int, int);
#endif

/* ADDRESS: GOLD 0x0047b8f0 */
/* ADDRESS: GOLDTL 0x00478d50 */
/* ADDRESS: GOLDDE 0x0047b900 */
void d2_DrawGrayscaleRleSprite(int x, int y, Surf16* s, Block* b)
{
	unsigned short* base;
	Row* r;
	int i;
	unsigned char cb;
	int v;
	unsigned char cr;
	unsigned char cg;
	unsigned short* p;
	unsigned short* px;
	Seg* seg;
	unsigned int j;
	unsigned int k;

	r = (Row*) ((char*) b + 0x32);
	seg = (Seg*) ((char*) r + 4);
	base = s->bits + (y * s->pitch + x);
	p = base;
	for (i = 0; i < b->row_count; i++) {
		for (j = 0; j < r->seg_count; j++) {
			px = (unsigned short*) (seg + 1);
			p += seg->offset >> 1;
			for (k = 0; k < seg->count; k++) {
#if defined(REBREW_GOLD)
				gfx_UnpackPixelRgb(*px, &cb, &cg, &cr);
				v = (((float) cr + (float) cb) * flt_0_2 + (float) cg * 0.59f);
				*p = d2_PackColorForPixelFormat(v, v, v);
#else
				gfx_UnpackPixelRgb(*px, &cb, &cg, &cr);
				v = (((double) cr + (double) cb) * 0.2 + (double) cg * dbl_0_59);
				*p = d2_PackColorForPixelFormat(v, v, v);
#endif
				px++;
				p++;
			}
			seg = (Seg*) ((char*) (seg + 1) + seg->count * 2);
		}
		base += s->pitch;
		p = base;
		r = (Row*) seg;
		seg = (Seg*) ((char*) r + 4);
	}
}
