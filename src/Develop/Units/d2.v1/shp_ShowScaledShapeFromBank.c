#include "Develop/Units/d2.v1/d2_gui.h"

#include <stdio.h>
#include <stdlib.h>

extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
extern char str_shp_ShowShapeFromBank_Shapenr_is_invalidate_Bank[];

int d2_DrawAlternateScaledSpriteNoop(int x, int y, char* surface, char* entry, int scale);
int d2_DrawScaledRleSprite(int x, int y, char* a3, char* e, int s);

int shp_ShowScaledShapeFromBank(int x, int y, char* surface, char* bank, int shapeIndex, char scale, int alt)
{
	char buf[0x80];
	char* entry;
	int save;
	int absScale;
	int result;

	result = 1;
	if (bank == 0) {
		return 0;
	}
	if (shapeIndex > *(unsigned short*) (bank + 0x2a)) {
		sprintf(buf, str_shp_ShowShapeFromBank_Shapenr_is_invalidate_Bank, bank + 0xa);
		return 0;
	}
	entry = bank + *(int*) (bank + shapeIndex * 4 + 0x45);
	if (shp_SuppressDraw == 0) {
		save = d2_RenderSurfaceWidth;
		d2_RenderSurfaceWidth = *(int*) (surface + 0x10);
		switch (*(unsigned char*) (entry + 0xc)) {
		case 0:
			return 0;
		case 1:
			if (scale < 0) {
				if (alt != 0) {
					result = d2_DrawAlternateScaledSpriteNoop(x, y, surface, entry, abs(scale));
				}
				else {
					result = d2_DrawScaledRleSprite(x, y, surface, entry, abs(scale));
				}
			}
			return result;
		case 2:
			return result;
		}
		d2_RenderSurfaceWidth = save;
	}
	absScale = abs(scale);
	d2_LastDrawnShapeWidth = *(unsigned short*) (entry + 6) / absScale;
	d2_LastDrawnShapeHeight = *(unsigned short*) (entry + 0xa) / absScale;
	return result;
}
