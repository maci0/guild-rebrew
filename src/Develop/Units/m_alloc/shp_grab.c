#include <string.h>
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/m_alloc/shp_shape_header.h"

extern char str_shp_t_GrabBit24NoRS_ShapeHeader[32];
extern char str_shp_t_ShapeHeader[18];
extern RGB_COLOR shp_KeyColor;
extern char str_shp_t_GrabBit8_ShapeHeader[27];
extern unsigned short shp_HalfPixelMask16;
extern char str_d2_shp_NewShape[16];

#define SHP_KEY_RGB shp_KeyColor
#if defined(REBREW_GOLD)
#define SHP_PITCH(p) ((unsigned short) (p))
#else
#define SHP_PITCH(p) (p)
#endif

char* m_alloc(unsigned int size, char* file);
#define SHP_KEY_RGB shp_KeyColor
#if defined(REBREW_GOLD)
unsigned int d3_PackSurfaceRgb(unsigned char r, unsigned char g, unsigned char b);
#define SHP_PACK_RGB d3_PackSurfaceRgb
#define SHP_PITCH(p) ((unsigned short) (p))
#else
short d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
#define SHP_PACK_RGB d2_PackColorForPixelFormat
#define SHP_PITCH(p) (p)
#endif
void m_FreeTracked(void* p);

void* m_alloc(unsigned int, char*);
int d2_PackColorForPixelFormat(unsigned char, unsigned char, unsigned char);
void shp_WriteFrameOffsets(int*, int*);

/* Crop one 24-bit bitmap block: scan the cells against the hole colour for the
   used bounds, repaint both row markers, copy the bounding rows into the block
   header and return a right-sized copy. */
/* ADDRESS: GOLD 0x0047a450 */
/* ADDRESS: GOLDTL 0x00477ae0 */
unsigned int* shp_GrabBit24NoRS(int x, int y, int width,
                                   int height, char* pixels, char a5, int stride)
{
	unsigned int* v6;
	unsigned int* v8;
	int col;
	int row;
	char* v20;
	char black[3];
	unsigned short xmin;
	unsigned short ymin;
	unsigned short xmax;
	unsigned short ymax;

	black[0] = 0;
	black[1] = 0;
	black[2] = 0;
	xmax = 0;
	xmin = width;
	ymax = 0;
	ymin = height;
	v6 = m_alloc((width * 0xc + 4) * height + 0x32, str_shp_t_GrabBit24NoRS_ShapeHeader);
	for (row = 0; row < height; row++) {
		for (col = 0; col < width; col++) {
			v20 = &pixels[((y + row) * SHP_PITCH(stride) + x + col) * 3];
			if (d2_CompareRgb(v20, (char*) &SHP_KEY_RGB) && col > (int) xmax) {
				xmax = col;
			}
			if (d2_CompareRgb(v20, (char*) &SHP_KEY_RGB) && col < (int) xmin) {
				xmin = col;
			}
			if (d2_CompareRgb(v20, (char*) &SHP_KEY_RGB) && row > (int) ymax) {
				ymax = row;
			}
			if (d2_CompareRgb(v20, (char*) &SHP_KEY_RGB) && row < (int) ymin) {
				ymin = row;
			}
		}
	}
	if (xmax < xmin || ymax < ymin) {
		xmax = 0;
		xmin = 0;
		ymax = 0;
		ymin = 0;
	}
	((SHP_SHAPE_HEADER*) v6)->f_4.u16 = xmin;
	((SHP_SHAPE_HEADER*) v6)->f_6.u16 = (xmax + 1);
	((SHP_SHAPE_HEADER*) v6)->f_8.u16 = ymin;
	((SHP_SHAPE_HEADER*) v6)->f_a.u16 = (ymax + 1);
	((SHP_SHAPE_HEADER*) v6)->f_e.u16 = xmin;
	((SHP_SHAPE_HEADER*) v6)->f_10.u16 = ymin;
	((SHP_SHAPE_HEADER*) v6)->f_12.u16 = (xmax + 1);
	((SHP_SHAPE_HEADER*) v6)->f_14.u16 = (ymax + 1);
	if (d2_CompareRgb((char*) &shp_KeyColorRedMask, black)) {
		for (row = 0; row < height; row++) {
			for (col = 0; col < width; col++) {
				v20 = &pixels[((y + row) * SHP_PITCH(stride) + x + col) * 3];
				if (!d2_CompareRgb(v20, (char*) shp_KeyColorBlue)) {
					xmin = col;
					ymin = row;
					d2_WritePixelRgb(v20, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
				}
				if (!d2_CompareRgb(v20, (char*) &shp_KeyColorRedMask)) {
					xmax = col;
					ymax = row;
					d2_WritePixelRgb(v20, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
				}
			}
		}
	}
	((SHP_SHAPE_HEADER*) v6)->f_16.u16 = xmin;
	((SHP_SHAPE_HEADER*) v6)->f_18.u16 = ymin;
	((SHP_SHAPE_HEADER*) v6)->f_1a.u16 = xmax;
	((SHP_SHAPE_HEADER*) v6)->f_1c.u16 = ymax;
	*v6 = 0x32;
	v8 = (unsigned int*) ((char*) v6 + 0x32);
	for (row = 0; row < (int) ((SHP_SHAPE_HEADER*) v6)->f_a.u16; row++) {
		memcpy(v8, &pixels[((y + row) * SHP_PITCH(stride) + x) * 3], ((SHP_SHAPE_HEADER*) v6)->f_6.u16 * 3);
		v8 = (unsigned int*) ((char*) v8 + ((SHP_SHAPE_HEADER*) v6)->f_6.u16 * 3);
		((SHP_SHAPE_HEADER*) v6)->f_2e.u32 += ((SHP_SHAPE_HEADER*) v6)->f_6.u16;
		*v6 += ((SHP_SHAPE_HEADER*) v6)->f_6.u16 * 3;
	}
	((SHP_SHAPE_HEADER*) v6)->f_2a.u32 = 0;
	*((char*) v6 + 0xd) = a5;
	((SHP_SHAPE_HEADER*) v6)->f_26.u32 = 0xffffffff;
	v8 = m_alloc(*v6, str_shp_t_ShapeHeader);
	memcpy(v8, v6, *v6);
	m_FreeTracked(v6);
	return v8;
}

/* ADDRESS: GOLD 0x0047ab20 */
/* ADDRESS: GOLDTL 0x004781e0 */
unsigned int* shp_GrabBit16(int x, int y, int width, int height, int srcBuf, char flags, int srcPitch)
{
	char* shapeBuf;
	unsigned int* result;
	unsigned short y0;
	unsigned short* q;
	unsigned short* p;
	unsigned short x0;
	unsigned short x1;
	unsigned short y1;
	int j;
	char* dst;
	char* row;
	int i;
	int rowstride;
	int bytes;
	unsigned int totalBytes;

	x0 = 0;
	y0 = 0;
	y1 = height;
	x1 = width;
	shapeBuf = m_alloc(height * (width * 8 + 4) + 0x32, str_shp_t_GrabBit8_ShapeHeader);
	i = 0;
	if (height > 0) {
#if defined(REBREW_GOLD)
		do {
			j = 0;
			if (width > 0) {
				q = (unsigned short*) (srcBuf + ((y + i) * SHP_PITCH(srcPitch) + x) * 2);
				do {
					if (*q != 0) {
						if (j > x0) {
							x0 = j;
						}
						if (j < x1) {
							x1 = j;
						}
						if (i > y0) {
							y0 = i;
						}
						if (i < y1) {
							y1 = i;
						}
					}
					j++;
					q++;
				} while (j < width);
			}
			i++;
		} while (i < height);
#else
		p = (unsigned short*) (srcBuf + (y * srcPitch + x) * 2);
		do {
			j = 0;
			if (width > 0) {
				q = p;
				do {
					if (*q != 0) {
						if (j > x0) {
							x0 = j;
						}
						if (j < x1) {
							x1 = j;
						}
						if (i > y0) {
							y0 = i;
						}
						if (i < y1) {
							y1 = i;
						}
					}
					j++;
					q++;
				} while (j < width);
			}
			i++;
			p += srcPitch;
		} while (i < height);
#endif
	}
	if (x0 < x1 || y0 < y1) {
		x0 = 0;
		x1 = 0;
		y1 = 0;
		y0 = 0;
	}
	((SHP_SHAPE_HEADER*) shapeBuf)->f_4.u16 = x1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 = x0 + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_8.u16 = y1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16 = y0 + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_e.u16 = x1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_10.u16 = y1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_12.u16 = x0 + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_14.u16 = y0 + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_16.u16 = x1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_18.u16 = y1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_1a.u16 = x0;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_1c.u16 = y0;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32 = 0x32;
	SHP_PACK_RGB(SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
	dst = shapeBuf + ((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32;
	i = 0;
	if (((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16 > 0) {
#if defined(REBREW_GOLD)
		bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
		rowstride = SHP_PITCH(srcPitch) * 2;
		row = (char*) (srcBuf + (y * SHP_PITCH(srcPitch) + x) * 2);
		do {
			memcpy(dst, row, bytes);
			dst += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_2e.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			i++;
			row += rowstride;
		} while (i < ((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16);
#else
		rowstride = srcPitch * 2;
		bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
		row = (char*) (srcBuf + (y * srcPitch + x) * 2);
		do {
			memcpy(dst, row, bytes);
			((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_2e.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16;
			bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			dst += bytes;
			i++;
			row += rowstride;
		} while (i < ((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16);
#endif
	}
	((SHP_SHAPE_HEADER*) shapeBuf)->f_2a.u32 = 0;
	shapeBuf[0xd] = flags;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_26.u32 = 0xffffffff;
	result = (unsigned int*) m_alloc(((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32, str_shp_t_ShapeHeader);
	totalBytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32;
	memcpy(result, shapeBuf, totalBytes);
	m_FreeTracked(shapeBuf);
	return result;
}

/* ADDRESS: GOLDTL 0x00479330 */
/* ADDRESS: GOLD 0x0047c0d0 */
int shp_Convert24To16(char* raw)
{
	char _pad_54[8];
	int _t449;
	register int _dummy_reg_32 = 0;
	register int _dummy_reg_30 = 0;
	register int _dummy_reg_82 = 0;
	int* in;
	int* src;
	register char* out;
	int j;
	int i;
	int k;
	int* res;
	int offs[0x360];
	unsigned short work[0x480];
	char* p;
	char* s;
	int size;

	src = (int*) raw;
	if (*(int*) ((char*) src + 0x26) != -1) {
		size = *src - *(int*) ((char*) src + 0x2e);
		res = ((int (*)(int, char)) m_alloc)(size, str_d2_shp_NewShape);
		memcpy(res, src, 0x32);

		*res = 0x32;
		((SHP_SHAPE_HEADER*) res)->f_c = 1;
		((SHP_SHAPE_HEADER*) res)->f_26.s32 = 0;
		((SHP_SHAPE_HEADER*) res)->f_2e.s32 = 0;
		p = (char*) src + 0x36;
		out = (char*) res + 0x36;
		in = (char*) src + 0x32;
		s = (char*) res + 0x32;
		for (j = 0; j < *(unsigned short*) ((char*) src + 0xa); j++) {
			*(int*) s = *in;
			*res += 4;
			offs[j] = (s - (char*) res);
			for (i = 0; i < *(unsigned int*) in; i++) {
				*(int*) out = (((unsigned int) *(int*) p * 2) / 3);
				*(int*) (out + 4) = *(int*) (p + 4);
				for (k = 0; k < *(unsigned int*) (p + 4); k++) {
					work[k] = d2_PackColorForPixelFormat(
						*(unsigned char*) (p + 8 + k * 3),
						*(unsigned char*) (p + 9 + k * 3),
						*(signed char*) (p + 10 + 3 * k)
					);
					if (work[k] == 0) {
						work[k] = ((int (*)(int, short, int)) d2_PackColorForPixelFormat)(5, 5, 5);
					}
					if (*(unsigned char*) ((char*) src + 0xd) == 1) {
						work[k] = ((work[k] >> 1) & shp_HalfPixelMask16);
					}
				}
				memcpy(out + 8, work, *(unsigned int*) (p + 4) * 2);
				((SHP_SHAPE_HEADER*) res)->f_26.s32 += 1;
				((SHP_SHAPE_HEADER*) res)->f_2e.s32 += *(int*) (p + 4);
				if (0) {
				}
				*res += *(int*) (p + 4) * 2 + 8;
				p += *(int*) (p + 4) * 3 + 8;
				out += *(int*) (out + 4) * 2 + 8;
			}
			in = p;
			s = out;
			p += 4;
			out = out + 4;
		}
		((SHP_SHAPE_HEADER*) res)->f_2a.s32 = *res;
		*res += ((SHP_SHAPE_HEADER*) res)->f_a.u16 * 4;
		shp_WriteFrameOffsets(offs, res);
		return (int) res;
	}
	size = *src - *(int*) ((char*) src + 0x2e);
	res = m_alloc(size, str_d2_shp_NewShape);
	memcpy(res, src, 0x32);

	((SHP_SHAPE_HEADER*) res)->f_26.s32 = -1;
	*res = 0x32;
	((SHP_SHAPE_HEADER*) res)->f_c = 1;
	((SHP_SHAPE_HEADER*) res)->f_2e.s32 = 0;
	in = (int*) ((char*) res + 0x32);
	for (j = 0; j < *(unsigned short*) ((char*) src + 0xa); j++) {
		i &= 0;
		for (; i < *(unsigned short*) ((char*) src + 6);) {
			s = (char*) src + (*(unsigned short*) ((char*) src + 6) * j + i) * 3 + 0x32;
			work[i] =
				d2_PackColorForPixelFormat(*(signed char*) s, *((unsigned char*) s + 1), *((unsigned char*) s + 0));
			if (*(unsigned char*) ((char*) src + 0xd) == 1) {
				work[i] = (shp_HalfPixelMask16 & (work[i] >> 1));
			}
			i++;
		}
		memcpy(in, work, *(unsigned short*) ((char*) src + 6) * 2);

		size = *(unsigned short*) ((char*) src + 6) * 2;
		in = (int*) ((char*) in + size);
		*res += size;
	}
	((SHP_SHAPE_HEADER*) res)->f_2a.s32 = 0;
	return (int) res;
}
