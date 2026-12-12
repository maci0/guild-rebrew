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
	int* src;
	int j;
	int* in;
	char* out;
	int i;
	int k;
	unsigned short work[0x480];
	int offs[0x360];
	int* res;
	char* p;
	char* s;
	int size;

	src = (int*) raw;
	if (*(int*) ((char*) src + 0x26) != -1) {
		size = *src - *(int*) ((char*) src + 0x2e);
		res = m_alloc(size, str_d2_shp_NewShape);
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
			offs[j] = (s - (char*) res);
			*res += 4;
			for (i = 0; i < *(unsigned int*) in; i++) {
				*(int*) out = (((unsigned int) *(int*) p * 2) / 3);
				*(int*) (out + 4) = *(int*) (p + 4);
				for (k = 0; k < *(unsigned int*) (p + 4); k++) {
					work[k] = d2_PackColorForPixelFormat(
						*(unsigned char*) (p + 8 + k * 3),
						*(unsigned char*) (p + 9 + k * 3),
						*(unsigned char*) (p + 10 + k * 3)
					);
					if (work[k] == 0) {
						work[k] = d2_PackColorForPixelFormat(5, 5, 5);
					}
					if (*(unsigned char*) ((char*) src + 0xd) == 1) {
						work[k] = ((work[k] >> 1) & shp_HalfPixelMask16);
					}
				}
				memcpy(out + 8, work, *(unsigned int*) (p + 4) * 2);
				((SHP_SHAPE_HEADER*) res)->f_26.s32 += 1;
				((SHP_SHAPE_HEADER*) res)->f_2e.s32 += *(int*) (p + 4);
				*res += *(int*) (p + 4) * 2 + 8;
				p += *(int*) (p + 4) * 3 + 8;
				out += *(int*) (out + 4) * 2 + 8;
			}
			in = p;
			s = out;
			p += 4;
			out += 4;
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
	out = (char*) res + 0x32;
	j = 0;
	if (j < *(unsigned short*) ((char*) src + 0xa)) {
		do {
			i = 0;
			while (i < *(unsigned short*) ((char*) src + 6)) {
				s = (char*) src + 0x32 +
					((*(unsigned short*) ((char*) src + 6) * j + i) * 2 +
					 (*(unsigned short*) ((char*) src + 6) * j + i));
				work[i] = d2_PackColorForPixelFormat(
					*(unsigned char*) s,
					*((unsigned char*) s + 1),
					*((unsigned char*) s + 2)
				);
				if (*(unsigned char*) ((char*) src + 0xd) == 1) {
					work[i] = ((work[i] >> 1) & shp_HalfPixelMask16);
				}
				i++;
			}
			memcpy(out, work, *(unsigned short*) ((char*) src + 6) * 2);

			size = *(unsigned short*) ((char*) src + 6) * 2;
			out += size;
			*res += size;
			j++;
		} while (j < *(unsigned short*) ((char*) src + 0xa));
	}
	((SHP_SHAPE_HEADER*) res)->f_2a.s32 = 0;
	return (int) res;
}
