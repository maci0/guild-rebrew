#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/d2.v1/shp_shape_header.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
/* No canonical header declares these yet; keep exact local externs. */
extern RGB_COLOR shp_KeyColor;
#define SHP_KEY_RGB shp_KeyColor
extern unsigned char shp_ActivePalette[1024];
#define SHP_PALETTE shp_ActivePalette
#define SHP_MARKER_A ((RGB_COLOR*) &shp_KeyColorRedMask)
#define SHP_MARKER_B ((RGB_COLOR*) shp_KeyColorBlue)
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
/* ADDRESS: GOLDDE 0x0047ad40 */
unsigned int* d2_GrabBit8(
	int xOffset,
	int yOffset,
	unsigned int width,
	unsigned int height,
	int pixelData,
	char mode,
	int stride
)
{
	unsigned short minx;
	unsigned short maxy;
	unsigned short maxx;
	unsigned short miny;
	unsigned char c;
	unsigned short gb;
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

	maxx = 0;
	minx = width;
	maxy = 0;
	miny = height;
	total = 0;
	buf = m_alloc((width * 8 + 4) * height + 0x32, "d2:shp:_GrabBit8:ShapeHeader");
	for (y = 0; y < (int) height; y++) {
		for (x = 0; x < (int) width; x++) {
			if (((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] && x > (int) maxx) {
				maxx = x;
			}
			if (((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] && x < (int) minx) {
				minx = x;
			}
			if (((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] && y > (int) maxy) {
				maxy = y;
			}
			if (((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] && y < (int) miny) {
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
	/* The game indexes by row only here: no pitch, no column. */
	for (y = 0; y < (int) height; y++) {
		for (x = 0; x < (int) width; x++) {
			if (SHP_PALETTE[((unsigned char*) pixelData)[y] * 4] == SHP_KEY_RGB.r &&
				SHP_PALETTE[((unsigned char*) pixelData)[y] * 4 + 1] == SHP_KEY_RGB.g &&
				SHP_PALETTE[((unsigned char*) pixelData)[y] * 4 + 2] == SHP_KEY_RGB.b) {
				((unsigned char*) pixelData)[y] = 0;
			}
		}
	}
	for (y = 0; y < (int) height; y++) {
		for (x = 0; x < (int) width; x++) {
			c = ((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x];
			if (SHP_PALETTE[c * 4] == SHP_MARKER_B->r && SHP_PALETTE[c * 4 + 1] == SHP_MARKER_B->g &&
				SHP_PALETTE[c * 4 + 2] == SHP_MARKER_B->b) {
				minx = x;
				miny = y;
				((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] = 0;
			}
			if (SHP_PALETTE[c * 4] == SHP_MARKER_A->r) {
				gb = *(unsigned short*) &SHP_MARKER_A->g;
				if (SHP_PALETTE[c * 4 + 1] == (unsigned char) gb &&
					SHP_PALETTE[c * 4 + 2] == ((unsigned char*) &gb)[1]) {
					maxx = x;
					maxy = y;
					((unsigned char*) pixelData)[(yOffset + y) * SHP_PITCH(stride) + xOffset + x] = 0;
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
			while (((unsigned char*) pixelData)[(yOffset + r) * SHP_PITCH(stride) + xOffset + x] == 0 &&
				   x < (int) ((SHP_SHAPE_HEADER*) buf)->f_6.u16) {
				x++;
				run[0]++;
			}
			while (((unsigned char*) pixelData)[run[1] + (yOffset + r) * SHP_PITCH(stride) + x + xOffset] != 0 &&
				   run[1] + x < ((SHP_SHAPE_HEADER*) buf)->f_6.u16) {
				run[1]++;
			}
			memcpy(run + 2, &((unsigned char*) pixelData)[(yOffset + r) * SHP_PITCH(stride) + xOffset + x], run[1]);
			if (run[1] > 0) {
				x += run[1] - 1;
			}
			else {
				x += run[1];
			}
			((SHP_SHAPE_HEADER*) buf)->f_2e.u32 += run[1];
			buf[0] += run[1] + 8;
			run = (unsigned int*) ((char*) buf + buf[0]);
			total++;
			runs++;
		}
		*rowhdr = runs;
	}
	((SHP_SHAPE_HEADER*) buf)->f_2a.u32 = buf[0];
	buf[0] += ((SHP_SHAPE_HEADER*) buf)->f_a.u16 * 4;
	shp_WriteFrameOffsets(tbl, (char*) buf);
	*((char*) buf + 0xd) = mode;
	((SHP_SHAPE_HEADER*) buf)->f_26.s32 = total;
	out = m_alloc(buf[0], "shp_t:ShapeHeader");
	memcpy(out, buf, buf[0]);
	m_FreeTracked(buf);
	return out;
}
