#include <string.h>

typedef struct RGB_COLOR {
	unsigned char r;
	unsigned char g;
	unsigned char b;
} RGB_COLOR;

typedef struct SHP_SHAPE_HEADER {
	union {
		int s32;
		unsigned int u32;
	} f_0;
	union {
		short s16;
		unsigned short u16;
	} f_4;
	union {
		short s16;
		unsigned short u16;
	} f_6;
	union {
		short s16;
		unsigned short u16;
	} f_8;
	union {
		short s16;
		unsigned short u16;
	} f_a;
	unsigned char f_c;
	char f_d;
	union {
		short s16;
		unsigned short u16;
	} f_e;
	union {
		short s16;
		unsigned short u16;
	} f_10;
	union {
		short s16;
		unsigned short u16;
	} f_12;
	union {
		short s16;
		unsigned short u16;
	} f_14;
	union {
		short s16;
		unsigned short u16;
	} f_16;
	union {
		short s16;
		unsigned short u16;
	} f_18;
	union {
		short s16;
		unsigned short u16;
	} f_1a;
	union {
		short s16;
		unsigned short u16;
	} f_1c;
} SHP_SHAPE_HEADER;

extern RGB_COLOR g_100f1a0;

void* m_alloc(unsigned int size, const char* tag);
void m_FreeTracked(void* ptr);
unsigned int d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
void shp_WriteFrameOffsets(const void* src, char* hdr);
/* ADDRESS: GOLD 0x0047a7c0 */
/* ADDRESS: GOLDTL 0x00477e70 */
/* ADDRESS: GOLDDE 0x0047a7d0 */
char* shp_EncodeSpriteBlock(
	int originX,
	int originY,
	int width,
	int height,
	int sourcePixels,
	unsigned char spriteMode,
#ifdef REBREW_GOLD
	unsigned short rowStride
#else
	int rowStride
#endif
)
{
#ifdef REBREW_GOLD
	unsigned short miny;
	unsigned short minx;
	unsigned short maxx;
	unsigned short maxy;
	unsigned short color;

	int offs[864];
	char* b;
	char* block;
	unsigned short* g;
	unsigned short* q;
	char* r;
	char* out;

	int total;
	int count;
	int i;
	int j;
	int runs;

	miny = height;
	minx = width;
	maxx = 0;
	maxy = 0;
	runs = 0;
	b = (char*) m_alloc((width * 8 + 4) * height + 0x32, "shp_t:GrabBit8:ShapeHeader");
	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j++) {
			if (((unsigned short*) sourcePixels)[(originY + i) * rowStride + originX + j] != 0) {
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
		}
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
	color = d2_PackColorForPixelFormat(g_100f1a0.r, g_100f1a0.g, g_100f1a0.b);
	g = (unsigned short*) sourcePixels;
	for (i = 0; i < ((SHP_SHAPE_HEADER*) b)->f_a.u16; i++) {
		block = b + ((SHP_SHAPE_HEADER*) b)->f_0.s32;
		total = 0;
		((SHP_SHAPE_HEADER*) b)->f_0.s32 += 4;
		q = (unsigned short*) (b + ((SHP_SHAPE_HEADER*) b)->f_0.s32);
		offs[i] = block - b;
		for (j = 0; j < ((SHP_SHAPE_HEADER*) b)->f_6.u16; j++) {
			*(int*) q = 0;
			*(int*) (q + 2) = 0;
			if (g[(originY + i) * rowStride + originX + j] == color) {
				while (1) {
					if (j >= ((SHP_SHAPE_HEADER*) b)->f_6.u16) {
						break;
					}
					j++;
					(*(int*) q)++;
					if (g[(originY + i) * rowStride + originX + j] != color) {
						break;
					}
				}
			}
			*(int*) q = *(int*) q * 2;
			while ((unsigned int) (j + *(int*) (q + 2)) < ((SHP_SHAPE_HEADER*) b)->f_6.u16 &&
				   g[(originY + i) * rowStride + originX + j + *(int*) (q + 2)] != color) {
				(*(int*) (q + 2))++;
			}
			memcpy(q + 4, &g[(originY + i) * rowStride + originX + j], *(int*) (q + 2) * 2);
			count = *(int*) (q + 2);
			if ((unsigned int) count > 0) {
				j = j + count - 1;
			}
			else {
				j = j + count;
			}
			*(int*) (b + 0x2e) += count;
			((SHP_SHAPE_HEADER*) b)->f_0.s32 += *(int*) (q + 2) * 2 + 8;
			q = (unsigned short*) (b + ((SHP_SHAPE_HEADER*) b)->f_0.s32);
			runs++;
			total++;
		}
		*(int*) block = total;
	}
	*(int*) (b + 0x2a) = ((SHP_SHAPE_HEADER*) b)->f_0.s32;
	((SHP_SHAPE_HEADER*) b)->f_0.s32 += ((SHP_SHAPE_HEADER*) b)->f_a.u16 << 2;
	shp_WriteFrameOffsets(&offs[0], b);
	b[0xd] = spriteMode;
	*(int*) (b + 0x26) = runs;
	out = (char*) m_alloc(((SHP_SHAPE_HEADER*) b)->f_0.s32, "shp_t:ShapeHeader");
	r = b;
	memcpy(out, r, ((SHP_SHAPE_HEADER*) b)->f_0.s32);
	m_FreeTracked(b);
	return out;
#else
	unsigned short miny;
	unsigned short minx;
	unsigned short maxy;
	unsigned short maxx;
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
	b = (char*) m_alloc((width * 8 + 4) * height + 0x32, "shp_t:GrabBit8:ShapeHeader");
	i = 0;
	if (height > 0) {
		p = (char*) (sourcePixels + (originX + originY * rowStride) * 2);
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
			p += rowStride * 2;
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
	color = d2_PackColorForPixelFormat(g_100f1a0.r, g_100f1a0.g, g_100f1a0.b);
	g = (char*) sourcePixels;
	i = 0;
	if (i < ((SHP_SHAPE_HEADER*) b)->f_a.u16) {
		rowstride = originY * rowStride;
		do {
			bytes = ((SHP_SHAPE_HEADER*) b)->f_0.s32;
			total = 0;
			block = b + bytes;
			((SHP_SHAPE_HEADER*) b)->f_0.s32 = bytes + 4;
			q = b + ((SHP_SHAPE_HEADER*) b)->f_0.s32;
			offs[i] = (block - b);
			for (j = 0; j < ((SHP_SHAPE_HEADER*) b)->f_6.u16;) {
				*(int*) q = 0;
				*(int*) (q + 4) = 0;
				if (*(unsigned short*) (g + (rowstride + originX + j) * 2) == (unsigned short) color) {
					while (1) {
						if (j >= ((SHP_SHAPE_HEADER*) b)->f_6.u16) {
							break;
						}
						j++;
						(*(int*) q)++;
						if (*(unsigned short*) (g + (rowstride + originX + j) * 2) != (unsigned short) color) {
							break;
						}
					}
				}
				*(int*) q = *(int*) q * 2;
				while ((unsigned int) (j + *(int*) (q + 4)) < ((SHP_SHAPE_HEADER*) b)->f_6.u16 &&
					   *(unsigned short*) (g + (rowstride + originX + j + *(int*) (q + 4)) * 2) !=
						   (unsigned short) color) {
					(*(int*) (q + 4))++;
				}
				memcpy(q + 8, g + (rowstride + originX + j) * 2, *(int*) (q + 4) * 2);
				count = *(int*) (q + 4);
				if ((unsigned int) count > 0) {
					j = j + count - 1;
				}
				else {
					j = j + count;
				}
				*(int*) (b + 0x2e) = *(int*) (b + 0x2e) + count;
				((SHP_SHAPE_HEADER*) b)->f_0.s32 = ((SHP_SHAPE_HEADER*) b)->f_0.s32 + *(int*) (q + 4) * 2 + 8;
				q = b + ((SHP_SHAPE_HEADER*) b)->f_0.s32;
				runs++;
				total++;
				j++;
			}
			*(int*) block = total;
			i++;
			rowstride = rowstride + rowStride;
		} while (i < ((SHP_SHAPE_HEADER*) b)->f_a.u16);
	}
	*(int*) (b + 0x2a) = ((SHP_SHAPE_HEADER*) b)->f_0.s32;
	((SHP_SHAPE_HEADER*) b)->f_0.s32 = ((SHP_SHAPE_HEADER*) b)->f_0.s32 + (((SHP_SHAPE_HEADER*) b)->f_a.u16 << 2);
	shp_WriteFrameOffsets(&offs[0], b);
	b[0xd] = spriteMode;
	*(int*) (b + 0x26) = runs;
	out = (char*) m_alloc(((SHP_SHAPE_HEADER*) b)->f_0.s32, "shp_t:ShapeHeader");
	q = out;
	p = b;
	memcpy(q, p, ((SHP_SHAPE_HEADER*) b)->f_0.s32);
	m_FreeTracked(b);
	return out;
#endif
}
