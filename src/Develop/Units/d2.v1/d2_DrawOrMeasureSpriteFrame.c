/* clang-format off */
#include <stdio.h>
#include <stdlib.h>
/* clang-format on */

extern int shp_SuppressDraw;                                        /* 0x00f8a630 */
extern int d2_RenderSurfaceWidth;                                   /* 0x005fed64 */
extern short d2_LastDrawnShapeWidth;                                /* 0x006f044c */
extern short d2_LastDrawnShapeHeight;                               /* 0x006f044e */
extern char str_shp_ShowShapeFromBank_Shapenr_is_invalidate_Bank[]; /* 0x005feea8 */

int d2_DrawScaledRemappedRleSprite(int x, int y, char* surface, char* e, int s);
int d2_DrawScaledRleSprite(int x, int y, char* surface, char* e, int s);

/* ADDRESS: GOLDDE 0x0047c830 */
int d2_DrawOrMeasureSpriteFrame(int x, int y, char* context, char* h, unsigned char idx, char scale, int alt)
{
	char buf[0x80];
	char* e;
	int save;
	int s;
	int r;

	r = 1;
	if (h == 0) {
		return 0;
	}
	if (idx > *(unsigned short*) (h + 0x2a)) {
		sprintf(buf, str_shp_ShowShapeFromBank_Shapenr_is_invalidate_Bank, h + 0xa);
		return 0;
	}
	e = h + *(int*) (h + idx * 4 + 0x45);
	if (shp_SuppressDraw == 0) {
		save = d2_RenderSurfaceWidth;
		d2_RenderSurfaceWidth = *(int*) (context + 0x10);
		switch (*(unsigned char*) (e + 0xc)) {
		case 0:
			return 0;
		case 1:
			if (scale < 0) {
				if (alt != 0) {
					r = d2_DrawScaledRemappedRleSprite(x, y, context, e, abs(scale));
				}
				else {
					r = d2_DrawScaledRleSprite(x, y, context, e, abs(scale));
				}
			}
			return r;
		case 2:
			return r;
		}
		d2_RenderSurfaceWidth = save;
	}
	s = abs(scale);
	d2_LastDrawnShapeWidth = *(unsigned short*) (e + 6) / s;
	d2_LastDrawnShapeHeight = *(unsigned short*) (e + 0xa) / s;
	return r;
}
