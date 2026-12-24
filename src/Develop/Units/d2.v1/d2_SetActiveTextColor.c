/* clang-format off */
#include "Develop/Units/d2.v1/rgb.h"
/* clang-format on */

/* The text color as a pair of 16-bit pixels; T&L keeps the components too. */
#ifdef REBREW_GOLD
typedef int COLOR_COMPONENT;
#define TEXT_COLOR shp_FillColor32
extern unsigned int shp_FillColor32;
#else
typedef unsigned char COLOR_COMPONENT;
#define TEXT_COLOR d2_ActiveTextColorPacked16
extern int d2_ActiveTextColorPacked16;
extern RGB_COLOR d2_ActiveTextColorRgb;
#endif

int d2_PackColorForPixelFormat(COLOR_COMPONENT r, COLOR_COMPONENT g, COLOR_COMPONENT b);

/* ADDRESS: GOLDTL 0x00479e00 */
/* ADDRESS: GOLDDETL 0x004692b0 */
/* ADDRESS: GOLDDE 0x0047ca10 */
void d2_SetActiveTextColor(COLOR_COMPONENT r, COLOR_COMPONENT g, COLOR_COMPONENT b)
{
	int packed_color;

	packed_color = d2_PackColorForPixelFormat(r, g, b);
	TEXT_COLOR = (packed_color << 16) | packed_color;
#ifndef REBREW_GOLD
	d2_ActiveTextColorRgb.r = r;
	d2_ActiveTextColorRgb.g = g;
	d2_ActiveTextColorRgb.b = b;
#endif
}
