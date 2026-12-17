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
