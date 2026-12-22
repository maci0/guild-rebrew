/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
extern unsigned char io_OptShowCursorTxt;
extern int d2_LastTextHeight;
extern int d2_LastTextWidth;
/* clang-format on */
void d2_SetCurrentFont(int);
void d2_RenderWrappedText(int, int, int, int, int, char*, int);
void d2_AddDirtyRect(int, int, int, int);

/* ADDRESS: GOLD 0x0052e080 */
/* ADDRESS: GOLDDE 0x0052e050 */
void d2_DrawHoverTooltip(void)
{
	if (d2_HoverTextBuffer[0] && *(char*) &io_OptShowCursorTxt) {
		d2_SetCurrentFont(0x54);
		d2_RenderWrappedText(
			*(short*) 0xf8a674 - 0x36,
			*(short*) 0xf8a676 + 0x34,
			0xa0,
			0x60,
			d2_ScreenSurface,
			d2_HoverTextBuffer,
			0xa8
		);
		d2_AddDirtyRect(*(int*) 0x6ed970, *(int*) 0x6ed974, d2_LastTextWidth, d2_LastTextHeight);
	}
}
