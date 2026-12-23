/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_LastTextMinX;
extern int d2_LastTextMinY;
extern unsigned char io_OptShowCursorTxt;
extern int d2_LastTextHeight;
extern int d2_LastTextWidth;
/* clang-format on */
void d2_SelectFont(int);
void d2_DrawWordWrappedText(int, int, int, int, int, char*, int);
void d2_AddDirtyRect(int, int, int, int);

/* ADDRESS: GOLD 0x0052e080 */
/* ADDRESS: GOLDDE 0x0052e050 */
void d2_DrawHoverTooltip(void)
{
	if (d2_HoverTextBuffer[0] && *(char*) &io_OptShowCursorTxt) {
		d2_SelectFont(0x54);
		d2_DrawWordWrappedText(
			*(short*) &d2_MouseX - 0x36,
			*(short*) ((char*) &d2_MouseX + 0x2) + 0x34,
			0xa0,
			0x60,
			d2_ScreenSurface,
			d2_HoverTextBuffer,
			0xa8
		);
		d2_AddDirtyRect(d2_LastTextMinX, d2_LastTextMinY, d2_LastTextWidth, d2_LastTextHeight);
	}
}
