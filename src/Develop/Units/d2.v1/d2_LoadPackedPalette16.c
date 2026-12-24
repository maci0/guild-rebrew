#include "Develop/Units/d2.v1/rgb.h"

#include <string.h>
extern int shp_LoadedPalettePointer;
extern unsigned short shp_LoadedPalette16[256];
extern RGB_COLOR shp_KeyColor;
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
	out = (unsigned short*) shp_LoadedPalette16;
	shp_LoadedPalettePointer = (int) out;
	end = (unsigned short*) &shp_KeyColor;
	p = src + 1;
	do {
		*out = d2_PackColorForPixelFormat(p[-1], p[0], p[1]);
		out++;
		p += 4;
	} while ((int) out < (int) end);
	return 1;
}
