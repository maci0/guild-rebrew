#include <string.h>
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/m_alloc/shp_shape_header.h"
extern char str_shp_t_GrabBit8_ShapeHeader[27];
extern char str_shp_t_ShapeHeader[18];

char* __cdecl m_alloc(unsigned int size, char* file);
extern RGB_COLOR shp_KeyColor;
#define SHP_KEY_RGB shp_KeyColor
#if defined(REBREW_GOLD)
unsigned int __cdecl d3_PackSurfaceRgb(unsigned char r, unsigned char g, unsigned char b);
#define SHP_PACK_RGB d3_PackSurfaceRgb
#define SHP_PITCH(p) ((unsigned short) (p))
#else
short __cdecl d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
#define SHP_PACK_RGB d2_PackColorForPixelFormat
#define SHP_PITCH(p) (p)
#endif
void __cdecl m_FreeTracked(void* p);

/* ADDRESS: GOLD 0x0047ab20 */
/* ADDRESS: GOLDTL 0x004781e0 */
unsigned int* __cdecl shp_GrabBit16(int x, int y, int width, int height, int srcBuf, char flags, int srcPitch)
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
			((SHP_SHAPE_HEADER*) shapeBuf)->f_2e.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			dst += bytes;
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
