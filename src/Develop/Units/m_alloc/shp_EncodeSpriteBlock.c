#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/m_alloc/shp_shape_header.h"

#include <string.h>
extern char str_shp_t_GrabBit8_ShapeHeader[27];
extern char str_shp_t_ShapeHeader[18];

int m_alloc(int size, char* tag);
void m_FreeTracked(void* p);
extern RGB_COLOR shp_KeyColor;
#if defined(REBREW_GOLD)
unsigned int d3_PackSurfaceRgb(unsigned char r, unsigned char g, unsigned char b);
#define SHP_PACK_RGB d3_PackSurfaceRgb
#define SHP_PITCH(p) ((unsigned short) (p))
#else
unsigned int d2_PackColorForPixelFormat(int r, int g, unsigned char b);
#define SHP_PACK_RGB d2_PackColorForPixelFormat
#define SHP_KEY_RGB_ADDR 0x100f1a0
#define SHP_PITCH(p) (p)
#endif

/* Block-encodes the colour-keyed sprite rectangle found inside the plane at
 * a5 (stride a7, origin a1) and returns the packed block buffer. */
/* ADDRESS: GOLD 0x0047a7c0 */
/* ADDRESS: GOLDTL 0x00477e70 */
char* shp_EncodeSpriteBlock(int a1, int a2, int width, int height, int a5, unsigned char a8, int a7)
{
	unsigned short miny;
	unsigned short minx;
	unsigned short maxy;
	unsigned short maxx;
	int keyw;
	unsigned int color;

	int offs[864];
	char* b;
	char* block;
	char* g;
	char* p;
	char* q;
	char* out;
	int rowstride;

	int total;
	int bytes;
	int count;
	int i;
	int j;
	int runs;

	miny = height;
	minx = width;
	maxy = 0;
	maxx = 0;
	runs = 0;
	b = (char*) m_alloc((width * 8 + 4) * height + 0x32, str_shp_t_GrabBit8_ShapeHeader);
	i = 0;
	if (height > 0) {
		p = (char*) (a5 + (a1 + a2 * SHP_PITCH(a7)) * 2);
		do {
			j = 0;
			if (width > 0) {
				q = p;
				do {
					if (*(unsigned short*) q != 0) {
						if (j > maxx) {
							maxx = j;
						}
						if (j < minx) {
							minx = j;
						}
						if (i > maxy) {
							maxy = i;
						}
						if (i < miny) {
							miny = i;
						}
					}
					j++;
					q += 2;
				} while (j < width);
			}
			i++;
			p += SHP_PITCH(a7) * 2;
		} while (i < height);
	}
	if (maxx < minx || maxy < miny) {
		maxx = 0;
		minx = 0;
		maxy = 0;
		miny = 0;
	}
	((SHP_SHAPE_HEADER*) b)->f_4.u16 = minx;
	((SHP_SHAPE_HEADER*) b)->f_6.u16 = maxx + 1;
	((SHP_SHAPE_HEADER*) b)->f_8.u16 = miny;
	((SHP_SHAPE_HEADER*) b)->f_a.u16 = maxy + 1;
	((SHP_SHAPE_HEADER*) b)->f_e.u16 = minx;
	((SHP_SHAPE_HEADER*) b)->f_10.u16 = miny;
	((SHP_SHAPE_HEADER*) b)->f_12.u16 = maxx + 1;
	((SHP_SHAPE_HEADER*) b)->f_14.u16 = maxy + 1;
	((SHP_SHAPE_HEADER*) b)->f_16.u16 = minx;
	((SHP_SHAPE_HEADER*) b)->f_18.u16 = miny;
	((SHP_SHAPE_HEADER*) b)->f_1a.u16 = maxx;
	((SHP_SHAPE_HEADER*) b)->f_1c.u16 = maxy;
	((SHP_SHAPE_HEADER*) b)->f_0.s32 = 0x32;
#if defined(REBREW_GOLD)
	color = SHP_PACK_RGB(shp_KeyColor.r, shp_KeyColor.g, shp_KeyColor.b);
#else
	keyw = *(unsigned short*) (SHP_KEY_RGB_ADDR + 1);
	color = SHP_PACK_RGB(*(unsigned char*) SHP_KEY_RGB_ADDR, keyw, (unsigned char) (keyw >> 8));
#endif
	g = (char*) a5;
	{
		for (i = 0, rowstride = a2 * SHP_PITCH(a7); i < ((SHP_SHAPE_HEADER*) b)->f_a.u16;) {
			bytes = ((SHP_SHAPE_HEADER*) b)->f_0.s32;
			total = 0;
			block = b + bytes;
			((SHP_SHAPE_HEADER*) b)->f_0.s32 = bytes + 4;
			q = b + ((SHP_SHAPE_HEADER*) b)->f_0.s32;
			offs[i] = (block - b);
			{
				for (j = 0; j < ((SHP_SHAPE_HEADER*) b)->f_6.u16;) {
					*(int*) q = 0;
					*(int*) (q + 4) = 0;
					if (*(unsigned short*) (g + (rowstride + a1 + j) * 2) == (unsigned short) color) {
						while (1) {
							if (j >= ((SHP_SHAPE_HEADER*) b)->f_6.u16) {
								break;
							}
							j++;
							(*(int*) q)++;
							if (*(unsigned short*) (g + (rowstride + a1 + j) * 2) != (unsigned short) color) {
								break;
							}
						}
					}
					*(int*) q = *(int*) q * 2;
					while ((unsigned int) (j + *(int*) (q + 4)) < ((SHP_SHAPE_HEADER*) b)->f_6.u16 &&
						   *(unsigned short*) (g + (rowstride + a1 + j + *(int*) (q + 4)) * 2) != (unsigned short) color
					) {
						(*(int*) (q + 4))++;
					}
					memcpy(q + 8, g + (rowstride + a1 + j) * 2, *(int*) (q + 4) * 2);
					count = *(int*) (q + 4);
					if ((unsigned int) count > 0) {
						j = j + count - 1;
					}
					else {
						j = j + count;
					}
					((SHP_SHAPE_HEADER*) b)->f_2e.s32 = ((SHP_SHAPE_HEADER*) b)->f_2e.s32 + count;
					((SHP_SHAPE_HEADER*) b)->f_0.s32 = ((SHP_SHAPE_HEADER*) b)->f_0.s32 + *(int*) (q + 4) * 2 + 8;
					q = b + ((SHP_SHAPE_HEADER*) b)->f_0.s32;
					runs++;
					total++;
					j++;
				}
			}
			*(int*) block = total;
			i++;
			rowstride = rowstride + SHP_PITCH(a7);
		}
	}
	((SHP_SHAPE_HEADER*) b)->f_2a.s32 = ((SHP_SHAPE_HEADER*) b)->f_0.s32;
	((SHP_SHAPE_HEADER*) b)->f_0.s32 = ((SHP_SHAPE_HEADER*) b)->f_0.s32 + (((SHP_SHAPE_HEADER*) b)->f_a.u16 << 2);
	shp_WriteFrameOffsets(&offs[0], b);
	b[0xd] = a8;
	((SHP_SHAPE_HEADER*) b)->f_26.s32 = runs;
	out = (char*) m_alloc(((SHP_SHAPE_HEADER*) b)->f_0.s32, str_shp_t_ShapeHeader);
	q = out;
	p = b;
	memcpy(q, p, ((SHP_SHAPE_HEADER*) b)->f_0.s32);
	m_FreeTracked(b);
	return out;
}
