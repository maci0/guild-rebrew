/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d2.v1/shp_shape_header.h"
#include "Develop/Units/Error/error_message.h"

#include <string.h>
/* clang-format on */
extern char str_shp_Convert8To16_Converting_of_NoReadAndSkip_Sha[70];

unsigned short d2_PackColorForPixelFormat(unsigned char, unsigned char, unsigned char);
extern char shp_ActivePalette[];

/* ADDRESS: GOLDTL 0x00479110 */
/* ADDRESS: GOLD 0x0047beb0 */
/* ADDRESS: GOLDDE 0x0047bec0 */
int shp_Convert8To16(char* raw)
{
	int* src;
	unsigned short pal[256];
	unsigned short work[0x480];
	int offs[0x360];
	int* res;
	unsigned char* s;
	unsigned char* d2;
	unsigned int* q;
	unsigned int* hdr;
	int i;
	unsigned int counter;
	unsigned int count;
	unsigned int j;
	char flag;
	unsigned int size;
	unsigned short* color;

	src = (int*) raw;
	if (((SHP_SHAPE_HEADER*) src)->f_26.s32 == -1) {
		ReportClientMessage(str_shp_Convert8To16_Converting_of_NoReadAndSkip_Sha);
		return 0;
	}
	size = ((SHP_SHAPE_HEADER*) src)->f_2e.u32;
	size += *src;
	res = m_alloc(size, "d2:shp:NewShape");
	memcpy(res, src, 0x32);
	((SHP_SHAPE_HEADER*) res)->f_26.s32 = 0;
	((SHP_SHAPE_HEADER*) res)->f_2e.s32 = 0;
	*res = 0x32;
	((SHP_SHAPE_HEADER*) res)->f_c = 1;
	s = (unsigned char*) src + 0x36;
	d2 = (unsigned char*) res + 0x36;
	q = (unsigned int*) ((char*) src + 0x32);
	hdr = (unsigned int*) ((char*) res + 0x32);
	color = pal;
	for (i = 0; i < 0x100; i++) {
		*color++ = d2_PackColorForPixelFormat(
			((unsigned char*) shp_ActivePalette)[i * 4],
			((unsigned char*) shp_ActivePalette)[i * 4 + 1],
			((unsigned char*) shp_ActivePalette)[i * 4 + 2]
		);
	}
	for (i = 0; i < ((SHP_SHAPE_HEADER*) raw)->f_a.u16; i++) {
		*hdr = *q;
		offs[i] = (char*) hdr - (char*) res;
		*res += 4;
		for (counter = 0; counter < *q; counter++) {
			*(unsigned int*) d2 = *(unsigned int*) s * 2;
			*(unsigned int*) (d2 + 4) = *(unsigned int*) (s + 4);
			count = *(unsigned int*) (s + 4);
			for (j = 0; j < count; j++) {
				flag = *((char*) src + 0xd);
				work[j] = pal[s[8 + j]];
				if (flag == 1) {
					work[j] = ((work[j] >> 1) & shp_HalfPixelMask16);
				}
			}
			memcpy(d2 + 8, work, count * 2);
			((SHP_SHAPE_HEADER*) res)->f_26.s32 += 1;
			((SHP_SHAPE_HEADER*) res)->f_2e.u32 += *(unsigned int*) (s + 4);
			*res += *(unsigned int*) (s + 4) * 2 + 8;
			s += *(unsigned int*) (s + 4) + 8;
			d2 += *(unsigned int*) (d2 + 4) * 2 + 8;
		}
		hdr = (unsigned int*) d2;
		d2 += 4;
		q = (unsigned int*) s;
		s += 4;
	}
	((SHP_SHAPE_HEADER*) res)->f_2a.s32 = *res;
	*res += ((SHP_SHAPE_HEADER*) res)->f_a.u16 * 4;
	shp_WriteFrameOffsets(offs, res);
	return (int) res;
}
