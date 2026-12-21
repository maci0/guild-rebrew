/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */

/* Gold counterpart of d2_NormalizeWindowButtonWidths (GOLDTL 0x0046c4e0):
 * widens every button (kind 9) of the window to the widest one plus 8, at least 0x80. */
/* ADDRESS: GOLD 0x0046fac0 */
/* ADDRESS: GOLDDE 0x0046fad0 */
void d2_EqualizeWindowButtonWidths(int win)
{
	GOLD_GUI_WINDOW* w;
	int maxw;
	int i;

	w = &d2_Windows[win];
	maxw = 0;
	for (i = 0; i < w->count; i++) {
		if (d2_Controls[w->list[i]].kind == 9 && d2_Controls[w->list[i]].w > maxw) {
			maxw = d2_Controls[w->list[i]].w;
		}
	}
	maxw += 8;
	if (maxw < 0x80) {
		maxw = 0x80;
	}
	for (i = 0; i < w->count; i++) {
		if (d2_Controls[w->list[i]].kind == 9) {
			*(int*) ((char*) &d2_Controls[w->list[i]] + 0x5c) = 1;
			d2_SetElementWidth(w->list[i], maxw);
		}
	}
}
