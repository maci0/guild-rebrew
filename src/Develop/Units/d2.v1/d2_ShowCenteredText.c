/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
/* clang-format on */

/* Offset of the paint box of a window. */
#ifdef REBREW_GOLD
#define WINDOW_PAINT_BOX 0x28
#else
#define WINDOW_PAINT_BOX 0x38
#endif

extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
extern int d2_LastTextMinX;
extern int d2_LastTextMinY;

void d2_SelectFont(int font);
void d2_DrawWordWrappedText(int x, int y, int width, int height, int unused, int text, int flags);
void d2_ClearPaintboxRect(int x, int y, int width, int height);
void d2_SetElementFont(int id, int font);

/* ADDRESS: GOLD 0x005bd210 */
/* ADDRESS: GOLDDETL 0x005aaef0 */
/* ADDRESS: GOLDDE 0x005bd0c0 */
void d2_ShowCenteredText(int text, int x, int y, int width, int font)
{
	int id;

	d2_SelectFont(font);
	if (*(int*) ((char*) &d2_Windows[d2_CurrentWindowId] + WINDOW_PAINT_BOX) != 0) {
		d2_DrawWordWrappedText(x - width / 2, y, width, 0x140, 0, text, 8);
		d2_ClearPaintboxRect(d2_LastTextMinX, d2_LastTextMinY, d2_LastTextWidth, d2_LastTextHeight);
	}
	id = d2_ShowTxt(x - width / 2, y, (char*) text, d2_CurrentWindowId);
	((D2_GUI_CONTROL*) d2_Controls)[id].value_06c = 1;
	((D2_GUI_CONTROL*) d2_Controls)[id].width = width;
	d2_SetElementFont(id, font);
}
