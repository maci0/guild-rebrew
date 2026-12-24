#ifdef REBREW_GOLD
/* d2_SetActiveTextColor -- r=d2_PackColorForPixelFormat(a,b,c); [0xf8a638] = (r<<16)|r. */

extern unsigned int shp_FillColor32;

int d2_PackColorForPixelFormat(int, int, int);

/* ADDRESS: GOLDDE 0x0047ca10 */
void d2_SetActiveTextColor(int a, int b, int c)
{
	int r;
	r = d2_PackColorForPixelFormat(a, b, c);
	shp_FillColor32 = (r << 0x10) | r;
}
#else
#include "Develop/Units/d2.v1/rgb.h"

extern int d2_ActiveTextColorPacked16;
extern RGB_COLOR d2_ActiveTextColorRgb;

int d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);

/* ADDRESS: GOLDTL 0x00479e00 */
/* ADDRESS: GOLDDETL 0x004692b0 */
void d2_SetActiveTextColor(unsigned char r, unsigned char g, unsigned char b)
{
	int packed_color;

	packed_color = d2_PackColorForPixelFormat(r, g, b);
	d2_ActiveTextColorPacked16 = (packed_color << 16) | packed_color;
	d2_ActiveTextColorRgb.r = r;
	d2_ActiveTextColorRgb.g = g;
	d2_ActiveTextColorRgb.b = b;
}
#endif
