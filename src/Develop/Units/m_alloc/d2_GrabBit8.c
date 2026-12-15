#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/m_alloc/shp_shape_header.h"

#include <string.h>
#pragma intrinsic(memcpy)
/* No canonical header declares these yet; keep exact local externs. */
extern RGB_COLOR shp_KeyColor;
#define SHP_KEY_RGB shp_KeyColor
extern char shp_ActivePalette[];
extern char str_d2_shp_GrabBit8_ShapeHeader[29];
extern char str_shp_t_ShapeHeader[18];
#define SHP_PALETTE shp_ActivePalette
#define SHP_MARKER_A_ADDR ((int) &shp_KeyColorRedMask)
#define SHP_MARKER_B_ADDR ((int) shp_KeyColorBlue)
#define SHP_TAG_TMP_ADDR ((int) str_d2_shp_GrabBit8_ShapeHeader)
#define SHP_TAG_OUT_ADDR ((int) str_shp_t_ShapeHeader)
#if defined(REBREW_GOLD)
#define SHP_PITCH(p) ((unsigned short) (p))
#else
#define SHP_PITCH(p) (p)
#endif

/* Lay out one text block: scan the 8-bit glyph rows for the used bounds,
   replace the two row markers with blanks, pack the glyph runs into the
   block and return a right-sized copy. */
/* ADDRESS: GOLD 0x0047ad30 */
/* ADDRESS: GOLDTL 0x00478400 */
unsigned int* d2_GrabBit8(
	int xOffset,
	int yOffset,
	unsigned int width,
	unsigned int height,
	int pixelData,
	char a5,
	int stride
)
{
	unsigned int v19;
	unsigned int v16;
	unsigned int v18;
	unsigned int v25;
	unsigned int v24;
	unsigned int v26;
	int v28;
	unsigned int* v7;
	int v13;
	int rowOfs;
	unsigned int v8;
	char v6;

	char* v9;
	int* v1;
	int v10;
	int* v14;
	unsigned short v12;
	unsigned int* v11;
	int v17[864];

	v8 = 0;
	v25 = 0;
	v16 = width;
	v24 = 0;
	v26 = height;
	v28 = 0;
	v18 = 0;
	v19 = height;
	v7 = m_alloc((width * 8 + 4) * height + 0x32, (char*) SHP_TAG_TMP_ADDR);
	if ((int) v19 > 0) {
		v13 = yOffset * SHP_PITCH(stride) + xOffset + pixelData;
		do {
			v8 = 0;
			if ((int) width > 0) {
				do {
					v6 = *(char*) (v13 + v8);
					if (v6 && (int) v8 > (int) (v25 & 0xffff)) {
						v25 = v8;
					}
					v6 = *(char*) (v13 + v8);
					if (v6 && (int) v8 < (int) (v16 & 0xffff)) {
						v16 = v8;
					}
					v6 = *(char*) (v13 + v8);
					if (v6 && (int) v18 > (int) (v24 & 0xffff)) {
						v24 = v18;
					}
					v6 = *(char*) (v13 + v8);
					if (v6 && (int) v18 < (int) (v26 & 0xffff)) {
						v26 = v18;
					}
					v8 += 1;
				} while ((int) v8 < (int) width);
			}
			v18 += 1;
			v13 += SHP_PITCH(stride);
		} while ((int) v18 < (int) v19);
	}
	if ((unsigned short) v25 < (unsigned short) v16 || (unsigned short) v24 < (unsigned short) v26) {
		v25 = 0;
		v16 = 0;
		v24 = 0;
		v26 = 0;
	}
	v8 = v25 + 1;
	v10 = v24 + 1;
	((SHP_SHAPE_HEADER*) v7)->f_4.s16 = v16;
	((SHP_SHAPE_HEADER*) v7)->f_a.s16 = (short) v10;
	((SHP_SHAPE_HEADER*) v7)->f_14.s16 = (short) v10;
	rowOfs = 0;
	((SHP_SHAPE_HEADER*) v7)->f_6.s16 = (short) v8;
	((SHP_SHAPE_HEADER*) v7)->f_8.s16 = (unsigned short) v26;
	((SHP_SHAPE_HEADER*) v7)->f_e.s16 = v16;
	((SHP_SHAPE_HEADER*) v7)->f_10.s16 = (unsigned short) v26;
	((SHP_SHAPE_HEADER*) v7)->f_12.s16 = (short) v8;
	if ((int) v19 > 0) {
		do {
			v19 = width;
			if ((int) width > 0) {
				do {
					v8 = (unsigned int) *(unsigned char*) (rowOfs + pixelData) * 4;
					if ((unsigned char) SHP_PALETTE[v8 + 0] == SHP_KEY_RGB.r &&
						(unsigned char) SHP_PALETTE[v8 + 1] ==
							(unsigned char) *(unsigned short*) ((char*) &SHP_KEY_RGB + 1) &&
						(unsigned char) SHP_PALETTE[v8 + 2] ==
							(unsigned char) (*(unsigned short*) ((char*) &SHP_KEY_RGB + 1) >> 8)) {
						*(char*) (rowOfs + pixelData) = 0;
					}
					v19 -= 1;
				} while (v19);
			}
			rowOfs += 1;
		} while (rowOfs < (int) height);
	}
	v19 = 0;
	if ((int) height > 0) {
		rowOfs = yOffset * SHP_PITCH(stride) + xOffset;
		rowOfs += pixelData;
		do {
			v18 = 0;
			if ((int) width > 0) {
				do {
					v6 = *(char*) (rowOfs + v18);
					if ((unsigned char) SHP_PALETTE[(unsigned char) v6 * 4 + 0] ==
						*(unsigned char*) SHP_MARKER_B_ADDR) {
						v12 = *(unsigned short*) (SHP_MARKER_B_ADDR + 1);
						if ((unsigned char) SHP_PALETTE[(unsigned char) v6 * 4 + 1] == (unsigned char) v12 &&
							(unsigned char) SHP_PALETTE[(unsigned char) v6 * 4 + 2] ==
								(unsigned char) *(unsigned char*) ((char*) &v12 + 1)) {
							v16 = v18;
							v26 = v19;
							*(char*) (rowOfs + v18) = 0;
						}
					}
					if ((unsigned char) SHP_PALETTE[(unsigned char) v6 * 4 + 0] ==
						*(unsigned char*) SHP_MARKER_A_ADDR) {
						v12 = *(unsigned short*) (SHP_MARKER_A_ADDR + 1);
						if ((unsigned char) SHP_PALETTE[(unsigned char) v6 * 4 + 1] == (unsigned char) v12 &&
							(unsigned char) SHP_PALETTE[(unsigned char) v6 * 4 + 2] ==
								(unsigned char) *(unsigned char*) ((char*) &v12 + 1)) {
							v25 = v18;
							v24 = v19;
							*(char*) (rowOfs + v18) = 0;
						}
					}
					v18 += 1;
				} while ((int) v18 < (int) width);
			}
			v19 += 1;
			rowOfs += SHP_PITCH(stride);
		} while ((int) v19 < (int) height);
	}
	((SHP_SHAPE_HEADER*) v7)->f_16.s16 = v16;
	((SHP_SHAPE_HEADER*) v7)->f_18.s16 = v26;
	((SHP_SHAPE_HEADER*) v7)->f_1a.s16 = v25;
	((SHP_SHAPE_HEADER*) v7)->f_1c.s16 = v24;
	*v7 = 0x32;
	v26 = 0;
	if (((SHP_SHAPE_HEADER*) v7)->f_a.u16 > 0) {
		v10 = yOffset * SHP_PITCH(stride);
		v9 = (char*) (v10 + xOffset + pixelData);
		rowOfs = v10;
		do {
			v16 = 0;
			v1 = (int*) (*v7 + (int) v7);
			*v7 = *v7 + 4;
			v14 = (int*) (*v7 + (int) v7);
			v17[v26] = (int) v1 - (int) v7;
			v10 = 0;
			if (((SHP_SHAPE_HEADER*) v7)->f_6.u16 > 0) {
				do {
					*v14 = 0;
					v14[1] = 0;
					v6 = *(char*) (v9 + v10);
					while (!v6 && v10 < (int) (((SHP_SHAPE_HEADER*) v7)->f_6.u16)) {
						v10 += 1;
						*v14 = *v14 + 1;
						v6 = *(char*) (v9 + v10);
					}
					while ((v6 = *(char*) (v14[1] + rowOfs + v10 + xOffset + pixelData)) &&
						   (unsigned int) (v14[1] + v10) < (unsigned int) ((SHP_SHAPE_HEADER*) v7)->f_6.u16) {
						v14[1] += 1;
						v6 = *(char*) (v14[1] + rowOfs + v10 + xOffset + pixelData);
					}
					memcpy(&v14[2], (char*) (v9 + v10), v14[1]);
					if ((unsigned int) v14[1] > 0) {
						v10 += v14[1] - 1;
					}
					else {
						v10 += v14[1];
					}
					((SHP_SHAPE_HEADER*) v7)->f_2e.s32 = ((SHP_SHAPE_HEADER*) v7)->f_2e.s32 + v14[1];
					v19 = v14[1] + 8;
					*v7 = *v7 + v19;
					v14 = (int*) (*v7 + (int) v7);
					v28 += 1;
					v16 += 1;
					v10 += 1;
				} while (v10 < (int) (((SHP_SHAPE_HEADER*) v7)->f_6.u16));
			}
			v26 += 1;
			rowOfs += SHP_PITCH(stride);
			v9 += SHP_PITCH(stride);
			*v1 = v16;
		} while ((int) v26 < (int) (((SHP_SHAPE_HEADER*) v7)->f_a.u16));
	}
	((SHP_SHAPE_HEADER*) v7)->f_2a.u32 = *v7;
	v19 = (unsigned int) ((SHP_SHAPE_HEADER*) v7)->f_a.u16 << 2;
	*v7 = *v7 + v19;
	shp_WriteFrameOffsets(v17, (char*) v7);
	*((char*) v7 + 0xd) = a5;
	((SHP_SHAPE_HEADER*) v7)->f_26.s32 = v28;
	v11 = m_alloc(*v7, (char*) SHP_TAG_OUT_ADDR);
	memcpy(v11, v7, *v7);
	m_FreeTracked(v7);
	return v11;
}
