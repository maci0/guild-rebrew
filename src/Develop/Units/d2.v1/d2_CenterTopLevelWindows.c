/* clang-format off */
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */

extern GuiObj d2_Forms[];       /* 0x00fb1020 */
extern int d2_ScreenHalfHeight; /* 0x00f8f088 */
extern int d2_ScreenHalfWidth;  /* 0x00f8f08c */

void d2_PositionControl(int x, int y, int slot);

/* ADDRESS: GOLDDE 0x00475600 */
void d2_CenterDialogWindows(int k)
{
	GuiObj* o;
	GOLD_GUI_WINDOW* w;
	int i;

	o = &d2_Forms[k];
	for (i = 0; i < o->count; i++) {
		w = &d2_Windows[o->wins[i]];
		if (d2_Controls[w->id].parent == 0) {
			d2_PositionControl(d2_ScreenHalfWidth - w->width / 2, d2_ScreenHalfHeight - w->height / 2, w->id);
		}
	}
}
