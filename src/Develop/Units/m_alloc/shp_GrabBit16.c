#include <string.h>
#include "Develop/Units/d2.v1/rgb.h"

char* __cdecl m_alloc(unsigned int size, char* file);
extern RGB_COLOR g_100f1a0;
#define SHP_KEY_RGB g_100f1a0
#if defined(REBREW_GOLD)
unsigned int __cdecl d3_PackSurfaceRgb(unsigned char r, unsigned char g, unsigned char b);
#define SHP_PACK_RGB d3_PackSurfaceRgb
#define SHP_TAG_TMP_ADDR 0x5fee00
#define SHP_TAG_OUT_ADDR 0x5fedb0
#define SHP_PITCH(p) ((unsigned short) (p))
#else
short __cdecl d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
#define SHP_PACK_RGB d2_PackColorForPixelFormat
#define SHP_TAG_TMP_ADDR 0x67d9c0
#define SHP_TAG_OUT_ADDR 0x67d970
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
	y1 = (unsigned short) height;
	x1 = (unsigned short) width;
	shapeBuf = m_alloc(height * (width * 8 + 4) + 0x32, (char*) SHP_TAG_TMP_ADDR);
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
							x0 = (unsigned short) j;
						}
						if (j < x1) {
							x1 = (unsigned short) j;
						}
						if (i > y0) {
							y0 = (unsigned short) i;
						}
						if (i < y1) {
							y1 = (unsigned short) i;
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
							x0 = (unsigned short) j;
						}
						if (j < x1) {
							x1 = (unsigned short) j;
						}
						if (i > y0) {
							y0 = (unsigned short) i;
						}
						if (i < y1) {
							y1 = (unsigned short) i;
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
	*(unsigned short*) (shapeBuf + 4) = x1;
	*(unsigned short*) (shapeBuf + 6) = x0 + 1;
	*(unsigned short*) (shapeBuf + 8) = y1;
	*(unsigned short*) (shapeBuf + 0xa) = y0 + 1;
	*(unsigned short*) (shapeBuf + 0xe) = x1;
	*(unsigned short*) (shapeBuf + 0x10) = y1;
	*(unsigned short*) (shapeBuf + 0x12) = x0 + 1;
	*(unsigned short*) (shapeBuf + 0x14) = y0 + 1;
	*(unsigned short*) (shapeBuf + 0x16) = x1;
	*(unsigned short*) (shapeBuf + 0x18) = y1;
	*(unsigned short*) (shapeBuf + 0x1a) = x0;
	*(unsigned short*) (shapeBuf + 0x1c) = y0;
	*(unsigned int*) shapeBuf = 0x32;
	SHP_PACK_RGB(SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
	dst = shapeBuf + *(unsigned int*) shapeBuf;
	i = 0;
	if (*(unsigned short*) (shapeBuf + 0xa) > 0) {
#if defined(REBREW_GOLD)
		bytes = *(unsigned short*) (shapeBuf + 6) * 2;
		rowstride = SHP_PITCH(srcPitch) * 2;
		row = (char*) (srcBuf + (y * SHP_PITCH(srcPitch) + x) * 2);
		do {
			memcpy(dst, row, bytes);
			*(unsigned int*) (shapeBuf + 0x2e) += *(unsigned short*) (shapeBuf + 6);
			*(unsigned int*) shapeBuf += *(unsigned short*) (shapeBuf + 6) * 2;
			bytes = *(unsigned short*) (shapeBuf + 6) * 2;
			dst += bytes;
			i++;
			row += rowstride;
		} while (i < *(unsigned short*) (shapeBuf + 0xa));
#else
		rowstride = srcPitch * 2;
		bytes = *(unsigned short*) (shapeBuf + 6) * 2;
		row = (char*) (srcBuf + (y * srcPitch + x) * 2);
		do {
			memcpy(dst, row, bytes);
			*(unsigned int*) shapeBuf += *(unsigned short*) (shapeBuf + 6) * 2;
			*(unsigned int*) (shapeBuf + 0x2e) += *(unsigned short*) (shapeBuf + 6);
			bytes = *(unsigned short*) (shapeBuf + 6) * 2;
			dst += bytes;
			i++;
			row += rowstride;
		} while (i < *(unsigned short*) (shapeBuf + 0xa));
#endif
	}
	*(unsigned int*) (shapeBuf + 0x2a) = 0;
	*(char*) (shapeBuf + 0xd) = flags;
	*(unsigned int*) (shapeBuf + 0x26) = 0xffffffff;
	result = (unsigned int*) m_alloc(*(unsigned int*) shapeBuf, (char*) SHP_TAG_OUT_ADDR);
	totalBytes = *(unsigned int*) shapeBuf;
	memcpy(result, shapeBuf, totalBytes);
	m_FreeTracked(shapeBuf);
	return result;
}
