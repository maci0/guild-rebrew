#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

extern GuiObj d2_Forms[]; /* 0x00fb1020 */

/* ADDRESS: GOLDDE 0x004754d0 */
void d2_SetGroupVisibility(int k, int flag)
{
	GuiObj* o;
	GOLD_GUI_WINDOW* w;
	int i;
	int j;

	o = &d2_Forms[k];
	if (o->used) {
		for (i = 0; i < o->count; i++) {
			w = &d2_Windows[o->wins[i]];
			for (j = 0; j < w->count; j++) {
				d2_Controls[w->list[j]].hidden = (flag == 0);
			}
		}
		o->shown = flag;
	}
}
