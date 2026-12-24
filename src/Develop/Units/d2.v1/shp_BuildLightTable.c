/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
/* ADDRESS: GOLD 0x00479cc0 */
/* d2_SetSurfaceClipRectGold: if(e){ e[0x24]=a; e[0x28]=b; e[0x2c]=a+c; e[0x30]=b+d; }. */

/* ADDRESS: GOLDDE 0x00479cd0 */
void d2_SetSurfaceClipRectGold(int a, int b, int c, int d, char* e)
{
	if (e != 0) {
		*(int*) (e + 0x24) = a;
		*(int*) (e + 0x28) = b;
		*(int*) (e + 0x2c) = a + c;
		*(int*) (e + 0x30) = b + d;
	}
}

extern unsigned short* shp_ColorRemapTable16;
#define shp_LightTable shp_ColorRemapTable16

/* ADDRESS: GOLD 0x00479cf0 */
/* ADDRESS: GOLDDE 0x00479d00 */
int shp_BuildLightTable(signed char bias)
{
	int i;
	unsigned char red = 0;
	unsigned char green = 0;
	unsigned char blue = 0;
	unsigned int color;

	shp_LightTable = m_alloc(0x20000, "d2:shp:shp_LightTable");
	if (shp_LightTable != 0) {
		for (i = 0; i < 0x10000; i++) {
			gfx_UnpackPixelRgb(i, &red, &green, &blue);
			if (blue < 255 - bias) {
				blue += bias;
			}
			else {
				blue = 255;
			}
			if (green < 255 - bias) {
				green += bias;
			}
			else {
				green = 255;
			}
			if (red < 255 - bias) {
				red += bias;
			}
			else {
				red = 255;
			}
			/* The three colour bytes are passed as bytes; the shared header declares int parameters. */
			color = ((unsigned int (*)(unsigned char, unsigned char, unsigned char)) d2_PackColorForPixelFormat)(
				red, green, blue
			);
			shp_LightTable[i] = (unsigned short) color;
		}
		return 1;
	}
	return 0;
}
