#include "Develop/Units/d2.v1/d2_gui.h"

/* d2_DrawAllSprites -- for table: if(*p) d2_DrawAnimatedSprite(*p, [0x6ed924]). */

int d2_DrawAnimatedSprite(int, int);

/* ADDRESS: GOLDDE 0x00476b10 */
void d2_DrawAllSprites(void)
{
	int p;
	for (p = (int) d2_OverlaySprites; p < ((int) d2_OverlaySprites + 0x80); p += 4) {
		if (*(int*) p != 0) {
			d2_DrawAnimatedSprite(*(int*) p, d2_ScreenSurface);
		}
	}
}
