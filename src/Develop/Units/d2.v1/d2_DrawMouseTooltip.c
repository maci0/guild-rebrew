/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char io_OptShowCursorTxt;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d2_SelectFont(int);
void d2_DrawWordWrappedText(int, int, int, int, int, char*, int);

/* ADDRESS: GOLDDETL 0x0051c090 */
void d2_DrawMouseTooltip(void)
{
	if (d2_HoverTextBuffer[0] != 0 && io_OptShowCursorTxt != 0) {
		d2_SelectFont(0x54);
		d2_DrawWordWrappedText(
			d2_MouseX - 0x36,
			d2_MouseY + 0x34,
			0xa0,
			0x60,
			d2_ScreenSurface,
			d2_HoverTextBuffer,
			0xa8
		);
	}
}
