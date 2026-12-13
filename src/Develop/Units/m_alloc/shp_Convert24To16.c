#include <string.h>
#include "Develop/Units/m_alloc/shp_shape_header.h"
extern unsigned short shp_HalfPixelMask16;
extern char str_d2_shp_NewShape[16];

void* m_alloc(unsigned int, char*);
int d2_PackColorForPixelFormat(unsigned char, unsigned char, unsigned char);
void shp_WriteFrameOffsets(int*, int*);

/* ADDRESS: GOLDTL 0x00479330 */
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
