#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

extern GuiObj d2_Forms[]; /* 0x00fb1020 */
#ifdef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[]; /* 0x00f8f120 */
#endif
extern int d2_ScreenHalfHeight; /* 0x00f8f088 */
extern int d2_ScreenHalfWidth; /* 0x00f8f08c */

void __cdecl d2_MoveElement(int x, int y, int slot);

void __cdecl d2_CenterTopLevelWindows(int k)
{
	GuiObj* o;
	GOLD_GUI_WINDOW* w;
	int i;

	o = &d2_Forms[k];
	for (i = 0; i < o->count; i++) {
		w = &d2_Windows[o->wins[i]];
		if (d2_Controls[w->id].parent == 0) {
			d2_MoveElement(d2_ScreenHalfWidth - w->width / 2, d2_ScreenHalfHeight - w->height / 2, w->id);
		}
	}
}
