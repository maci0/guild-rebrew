#include "Develop/Units/d2.v1/rgb.h"

extern int d2_ActiveTextColorPacked16;
extern RGB_COLOR d2_ActiveTextColorRgb;

int __cdecl d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);

/* ADDRESS: GOLDTL 0x00479e00 */
/* ADDRESS: GOLDDE 0x004692b0 */
void __cdecl d2_SetActiveTextColor(unsigned char r, unsigned char g, unsigned char b)
{
	int c;

	c = d2_PackColorForPixelFormat(r, g, b);
	d2_ActiveTextColorPacked16 = (c << 16) | c;
	d2_ActiveTextColorRgb.r = r;
	d2_ActiveTextColorRgb.g = g;
	d2_ActiveTextColorRgb.b = b;
}
