#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

void __cdecl d2_SetElementWidth(int slot, int w);

/* Gold counterpart of d2_NormalizeWindowButtonWidths (GOLDTL 0x0046c4e0):
 * widens every button (kind 9) of the window to the widest one plus 8, at least 0x80. */
/* ADDRESS: GOLD 0x0046fac0 */
void __cdecl d2_EqualizeWindowButtonWidths(int win)
{
	GOLD_GUI_WINDOW* w;
	int maxw;
	int i;

	w = &g_f8f120[win];
	maxw = 0;
	for (i = 0; i < w->count; i++) {
		if (g_00f8f080[w->list[i]].kind == 9 && g_00f8f080[w->list[i]].w > maxw) {
			maxw = g_00f8f080[w->list[i]].w;
		}
	}
	maxw += 8;
	if (maxw < 0x80) {
		maxw = 0x80;
	}
	for (i = 0; i < w->count; i++) {
		if (g_00f8f080[w->list[i]].kind == 9) {
			*(int*) ((char*) &g_00f8f080[w->list[i]] + 0x5c) = 1;
			d2_SetElementWidth(w->list[i], maxw);
		}
	}
}
