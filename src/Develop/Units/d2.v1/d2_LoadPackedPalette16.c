#include <string.h>
extern char shp_ActivePalette[];

extern int d2_PackColorForPixelFormat(char a, char b, char c);

/* ADDRESS: GOLDTL 0x00479830 */
int d2_LoadPackedPalette16(unsigned char* src)
{
	unsigned short* out;
	unsigned short* end;
	unsigned char* p;

	if (src == 0) {
		return 0;
	}
	memcpy((void*) shp_ActivePalette, src, 0x400);
	out = (unsigned short*) 0x100efa0;
	*(int*) 0x100f1b4 = (int) out;
	end = (unsigned short*) 0x100f1a0;
	p = src + 1;
	do {
		*out = d2_PackColorForPixelFormat(p[-1], p[0], p[1]);
		out++;
		p += 4;
	} while ((int) out < (int) end);
	return 1;
}
