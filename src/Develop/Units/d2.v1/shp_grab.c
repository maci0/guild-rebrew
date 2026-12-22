#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/d2.v1/shp_shape_header.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

extern char str_shp_t_GrabBit24NoRS_ShapeHeader[32];
extern char str_shp_t_ShapeHeader[18];
extern RGB_COLOR shp_KeyColor;
extern char str_shp_t_GrabBit8_ShapeHeader[27];
/* shp_HalfPixelMask16 declared in d2_gui.h */
extern char str_d2_shp_NewShape[16];

#define SHP_KEY_RGB shp_KeyColor
#if defined(REBREW_GOLD)
#define SHP_TAG_TMP_ADDR "shp_t:GrabBit24:ShapeHeader"
#define SHP_PITCH(p) ((unsigned short) (p))
#else
#define SHP_TAG_TMP_ADDR "shp_t:GrabBit24:ShapeHeader"
#define SHP_PITCH(p) (p)
#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
unsigned int d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
#else
int d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
#endif
#define SHP_PACK_RGB d2_PackColorForPixelFormat
#else
short d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
#define SHP_PACK_RGB d2_PackColorForPixelFormat
#endif

/* Lay out one wide-glyph text block: scan the three-byte glyph cells for the
   used bounds, blank the two row markers, pack each glyph run into the block
   and return a right-sized copy. */
/* ADDRESS: GOLD 0x00479f30 */
/* ADDRESS: GOLDTL 0x00477590 */
/* ADDRESS: GOLDDE 0x00479f40 */
unsigned int* shp_GrabBit24(
	int originX,
	int originY,
	unsigned int width,
	unsigned int height,
	int pixels,
	char spriteMode,
	int rowStride
)
{
	unsigned short minx;
	unsigned short maxy;
	unsigned short maxx;
	unsigned short miny;
	char ref[3];
	int runs;
	int total;
	int tbl[864];
	unsigned int* buf;
	unsigned int* out;
	unsigned int* rowhdr;
	unsigned int* run;
	int x;
	int y;
	int r;
	int stride;

	ref[0] = 0;
	ref[1] = 0;
	ref[2] = 0;
	maxx = 0;
	minx = width;
	maxy = 0;
	miny = height;
	total = 0;
	buf = m_alloc((width * 0xc + 4) * height + 0x32, (char*) SHP_TAG_TMP_ADDR);
	for (y = 0; y < (int) height; y++) {
		for (x = 0; x < (int) width; x++) {
			stride = pixels + ((originY + y) * SHP_PITCH(rowStride) + originX + x) * 3;
			if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && x > (int) maxx) {
				maxx = x;
			}
			if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && x < (int) minx) {
				minx = x;
			}
			if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && y > (int) maxy) {
				maxy = y;
			}
			if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && y < (int) miny) {
				miny = y;
			}
		}
	}
	if (maxx < minx || maxy < miny) {
		maxx = 0;
		minx = 0;
		maxy = 0;
		miny = 0;
	}
	((SHP_SHAPE_HEADER*) buf)->f_4.u16 = minx;
	((SHP_SHAPE_HEADER*) buf)->f_6.u16 = (maxx + 1);
	((SHP_SHAPE_HEADER*) buf)->f_8.u16 = miny;
	((SHP_SHAPE_HEADER*) buf)->f_a.u16 = (maxy + 1);
	((SHP_SHAPE_HEADER*) buf)->f_e.u16 = minx;
	((SHP_SHAPE_HEADER*) buf)->f_10.u16 = miny;
	((SHP_SHAPE_HEADER*) buf)->f_12.u16 = (maxx + 1);
	((SHP_SHAPE_HEADER*) buf)->f_14.u16 = (maxy + 1);
	if (d2_CompareRgb((char*) &shp_KeyColorRedMask, ref)) {
		for (y = 0; y < (int) height; y++) {
			for (x = 0; x < (int) width; x++) {
				stride = pixels + ((originY + y) * SHP_PITCH(rowStride) + originX + x) * 3;
				if (d2_CompareRgb((char*) shp_KeyColorBlue, ref) &&
					!d2_CompareRgb((char*) stride, (char*) shp_KeyColorBlue)) {
					minx = x;
					miny = y;
					d2_WritePixelRgb((char*) stride, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
				}
				if (!d2_CompareRgb((char*) stride, (char*) &shp_KeyColorRedMask)) {
					maxx = x;
					maxy = y;
					d2_WritePixelRgb((char*) stride, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
				}
			}
		}
	}
	((SHP_SHAPE_HEADER*) buf)->f_16.u16 = minx;
	((SHP_SHAPE_HEADER*) buf)->f_18.u16 = miny;
	((SHP_SHAPE_HEADER*) buf)->f_1a.u16 = maxx;
	((SHP_SHAPE_HEADER*) buf)->f_1c.u16 = maxy;
	buf[0] = 0x32;
	for (r = 0; r < (int) ((SHP_SHAPE_HEADER*) buf)->f_a.u16; r++) {
		runs = 0;
		rowhdr = (unsigned int*) ((char*) buf + buf[0]);
		buf[0] += 4;
		run = (unsigned int*) ((char*) buf + buf[0]);
		tbl[r] = (char*) rowhdr - (char*) buf;
		for (x = 0; x < (int) ((SHP_SHAPE_HEADER*) buf)->f_6.u16; x++) {
			run[0] = 0;
			run[1] = 0;
			while (x < (int) ((SHP_SHAPE_HEADER*) buf)->f_6.u16 &&
				   !d2_CompareRgb(
					   (char*) (pixels + (x + (originY + r) * SHP_PITCH(rowStride) + originX) * 3),
					   (char*) &SHP_KEY_RGB
				   )) {
				x++;
				run[0]++;
			}
			run[0] *= 3;
			while (run[1] + x < ((SHP_SHAPE_HEADER*) buf)->f_6.u16 &&
				   d2_CompareRgb(
					   (char*) (pixels + (run[1] + (originY + r) * SHP_PITCH(rowStride) + x + originX) * 3),
					   (char*) &SHP_KEY_RGB
				   )) {
				run[1]++;
			}
			memcpy(run + 2, (char*) (pixels + ((originY + r) * SHP_PITCH(rowStride) + originX + x) * 3), run[1] * 3);
			x += run[1] - 1;
			((SHP_SHAPE_HEADER*) buf)->f_2e.u32 += run[1];
			buf[0] += run[1] * 3 + 8;
			run = (unsigned int*) ((char*) buf + buf[0]);
			total++;
			runs++;
		}
		*rowhdr = runs;
	}
	((SHP_SHAPE_HEADER*) buf)->f_2a.u32 = buf[0];
	buf[0] += ((SHP_SHAPE_HEADER*) buf)->f_a.u16 * 4;
	shp_WriteFrameOffsets(tbl, (char*) buf);
	*((char*) buf + 0xd) = spriteMode;
	((SHP_SHAPE_HEADER*) buf)->f_26.s32 = total;
	out = m_alloc(buf[0], str_shp_t_ShapeHeader);
	memcpy(out, buf, buf[0]);
	m_FreeTracked(buf);
	return out;
}

/* Crop one 24-bit bitmap block: scan the cells against the hole colour for the
   used bounds, repaint both row markers, copy the bounding rows into the block
   header and return a right-sized copy. */
/* ADDRESS: GOLD 0x0047a450 */
/* ADDRESS: GOLDTL 0x00477ae0 */
/* ADDRESS: GOLDDE 0x0047a460 */
unsigned int* shp_GrabBit24NoRS(int x, int y, int width, int height, char* pixels, char spriteMode, int stride)
{
	unsigned int* working_shape;
	unsigned int* output_cursor;
	unsigned int* result;
	int col;
	int row;
	char* source_pixel;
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
	working_shape = m_alloc((width * 0xc + 4) * height + 0x32, str_shp_t_GrabBit24NoRS_ShapeHeader);
	for (row = 0; row < height; row++) {
		for (col = 0; col < width; col++) {
			source_pixel = &pixels[((y + row) * SHP_PITCH(stride) + x + col) * 3];
			if (d2_CompareRgb(source_pixel, (char*) &SHP_KEY_RGB) && col > (int) xmax) {
				xmax = col;
			}
			if (d2_CompareRgb(source_pixel, (char*) &SHP_KEY_RGB) && col < (int) xmin) {
				xmin = col;
			}
			if (d2_CompareRgb(source_pixel, (char*) &SHP_KEY_RGB) && row > (int) ymax) {
				ymax = row;
			}
			if (d2_CompareRgb(source_pixel, (char*) &SHP_KEY_RGB) && row < (int) ymin) {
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
	((SHP_SHAPE_HEADER*) working_shape)->f_4.u16 = xmin;
	((SHP_SHAPE_HEADER*) working_shape)->f_6.u16 = (xmax + 1);
	((SHP_SHAPE_HEADER*) working_shape)->f_8.u16 = ymin;
	((SHP_SHAPE_HEADER*) working_shape)->f_a.u16 = (ymax + 1);
	((SHP_SHAPE_HEADER*) working_shape)->f_e.u16 = xmin;
	((SHP_SHAPE_HEADER*) working_shape)->f_10.u16 = ymin;
	((SHP_SHAPE_HEADER*) working_shape)->f_12.u16 = (xmax + 1);
	((SHP_SHAPE_HEADER*) working_shape)->f_14.u16 = (ymax + 1);
	if (d2_CompareRgb((char*) &shp_KeyColorRedMask, black)) {
		for (row = 0; row < height; row++) {
			for (col = 0; col < width; col++) {
				source_pixel = &pixels[((y + row) * SHP_PITCH(stride) + x + col) * 3];
				if (!d2_CompareRgb(source_pixel, (char*) shp_KeyColorBlue)) {
					xmin = col;
					ymin = row;
					d2_WritePixelRgb(source_pixel, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
				}
				if (!d2_CompareRgb(source_pixel, (char*) &shp_KeyColorRedMask)) {
					xmax = col;
					ymax = row;
					d2_WritePixelRgb(source_pixel, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
				}
			}
		}
	}
	((SHP_SHAPE_HEADER*) working_shape)->f_16.u16 = xmin;
	((SHP_SHAPE_HEADER*) working_shape)->f_18.u16 = ymin;
	((SHP_SHAPE_HEADER*) working_shape)->f_1a.u16 = xmax;
	((SHP_SHAPE_HEADER*) working_shape)->f_1c.u16 = ymax;
	*working_shape = 0x32;
	output_cursor = (unsigned int*) ((char*) working_shape + 0x32);
	for (row = 0; row < (int) ((SHP_SHAPE_HEADER*) working_shape)->f_a.u16; row++) {
		memcpy(
			output_cursor,
			&pixels[((y + row) * SHP_PITCH(stride) + x) * 3],
			((SHP_SHAPE_HEADER*) working_shape)->f_6.u16 * 3
		);
		output_cursor = (unsigned int*) ((char*) output_cursor + ((SHP_SHAPE_HEADER*) working_shape)->f_6.u16 * 3);
		((SHP_SHAPE_HEADER*) working_shape)->f_2e.u32 += ((SHP_SHAPE_HEADER*) working_shape)->f_6.u16;
		*working_shape += ((SHP_SHAPE_HEADER*) working_shape)->f_6.u16 * 3;
	}
	((SHP_SHAPE_HEADER*) working_shape)->f_2a.u32 = 0;
	*((char*) working_shape + 0xd) = spriteMode;
	((SHP_SHAPE_HEADER*) working_shape)->f_26.u32 = 0xffffffff;
	result = m_alloc(*working_shape, str_shp_t_ShapeHeader);
	memcpy(result, working_shape, *working_shape);
	m_FreeTracked(working_shape);
	return result;
}

/* ADDRESS: GOLD 0x0047ab20 */
/* ADDRESS: GOLDTL 0x004781e0 */
/* ADDRESS: GOLDDE 0x0047ab30 */
unsigned int* shp_GrabBit16(int x, int y, int width, int height, int srcBuf, char flags, int srcPitch)
{
	char* shapeBuf;
	unsigned int* result;
	unsigned short max_y;
	unsigned short* pixel;
	unsigned short* scanline;
	unsigned short max_x;
	unsigned short min_x;
	unsigned short min_y;
	int column;
	char* write_cursor;
	char* source_row;
	int row_index;
	int pitch_bytes;
	int row_bytes;
	unsigned int totalBytes;

	max_x = 0;
	max_y = 0;
	min_y = height;
	min_x = width;
	shapeBuf = m_alloc(height * (width * 8 + 4) + 0x32, str_shp_t_GrabBit8_ShapeHeader);
	row_index = 0;
	if (height > 0) {
#if defined(REBREW_GOLD)
		do {
			column = 0;
			if (width > 0) {
				pixel = (unsigned short*) (srcBuf + ((y + row_index) * SHP_PITCH(srcPitch) + x) * 2);
				do {
					if (*pixel != 0) {
						if (column > max_x) {
							max_x = column;
						}
						if (column < min_x) {
							min_x = column;
						}
						if (row_index > max_y) {
							max_y = row_index;
						}
						if (row_index < min_y) {
							min_y = row_index;
						}
					}
					column++;
					pixel++;
				} while (column < width);
			}
			row_index++;
		} while (row_index < height);
#else
		scanline = (unsigned short*) (srcBuf + (y * srcPitch + x) * 2);
		do {
			column = 0;
			if (width > 0) {
				pixel = scanline;
				do {
					if (*pixel != 0) {
						if (column > max_x) {
							max_x = column;
						}
						if (column < min_x) {
							min_x = column;
						}
						if (row_index > max_y) {
							max_y = row_index;
						}
						if (row_index < min_y) {
							min_y = row_index;
						}
					}
					column++;
					pixel++;
				} while (column < width);
			}
			row_index++;
			scanline += srcPitch;
		} while (row_index < height);
#endif
	}
	if (max_x < min_x || max_y < min_y) {
		max_x = 0;
		min_x = 0;
		min_y = 0;
		max_y = 0;
	}
	((SHP_SHAPE_HEADER*) shapeBuf)->f_4.u16 = min_x;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 = max_x + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_8.u16 = min_y;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16 = max_y + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_e.u16 = min_x;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_10.u16 = min_y;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_12.u16 = max_x + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_14.u16 = max_y + 1;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_16.u16 = min_x;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_18.u16 = min_y;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_1a.u16 = max_x;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_1c.u16 = max_y;
	((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32 = 0x32;
	SHP_PACK_RGB(SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
	write_cursor = shapeBuf + ((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32;
	row_index = 0;
	if (((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16 > 0) {
#if defined(REBREW_GOLD)
		row_bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
		pitch_bytes = SHP_PITCH(srcPitch) * 2;
		source_row = (char*) (srcBuf + (y * SHP_PITCH(srcPitch) + x) * 2);
		do {
			memcpy(write_cursor, source_row, row_bytes);
			write_cursor += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_2e.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			row_bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			row_index++;
			source_row += pitch_bytes;
		} while (row_index < ((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16);
#else
		pitch_bytes = srcPitch * 2;
		row_bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
		source_row = (char*) (srcBuf + (y * srcPitch + x) * 2);
		do {
			memcpy(write_cursor, source_row, row_bytes);
			row_bytes = ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			write_cursor += row_bytes;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_2e.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16;
			((SHP_SHAPE_HEADER*) shapeBuf)->f_0.u32 += ((SHP_SHAPE_HEADER*) shapeBuf)->f_6.u16 * 2;
			row_index++;
			source_row += pitch_bytes;
		} while (row_index < ((SHP_SHAPE_HEADER*) shapeBuf)->f_a.u16);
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

/* ADDRESS: GOLD 0x0047c0d0 */
/* ADDRESS: GOLDTL 0x00479330 */
/* ADDRESS: GOLDDE 0x0047c0e0 */
int shp_Convert24To16(char* raw)
{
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
			size = *res;
			offs[j] = (s - (char*) res);
			*res = size + 4;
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
	p = (char*) src + 0x32;
	for (j = 0; j < *(unsigned short*) ((char*) src + 0xa); j++) {
		i &= 0;
		for (; i < *(unsigned short*) ((char*) src + 6);) {
			s = p + (*(unsigned short*) ((char*) src + 6) * j + i) * 3;
			work[i] =
				d2_PackColorForPixelFormat(*(unsigned char*) s, *((unsigned char*) s + 1), *((unsigned char*) s + 2));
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
