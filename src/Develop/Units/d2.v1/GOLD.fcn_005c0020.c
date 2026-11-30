#include "Develop/Units/d2.v1/gold_window.h"

extern int d2_CurrentWindowId;

int __cdecl d2_SetForm(int k, int i);
int __cdecl io_AppendText(int, ...);
int __cdecl d2_ClearWindowChildren(int win, int keep);
void __cdecl d2_AddWindowScrollButtons(int, int, int, int, int);

/* Selects form stage `stage` and clears its window. With a text stage other than -1, fills it,
 * adds scroll buttons and returns 0; otherwise returns the window's previous scroll limit. */
/* ADDRESS: GOLD 0x005c0020 */
int __cdecl fcn_005c0020(int form, int stage, int textStage)
{
	int w;
	int win;

	d2_SetForm(form, stage);
	w = g_f8f120[d2_CurrentWindowId].limit;
	io_AppendText((int) "$C");
	d2_ClearWindowChildren(d2_CurrentWindowId, 1);
	if (textStage != -1) {
		win = d2_CurrentWindowId;
		g_f8f120[d2_CurrentWindowId].limit = 0;
		d2_SetForm(form, textStage);
		io_AppendText((int) "$C");
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, win, 0x767);
		d2_SetForm(form, stage);
		return 0;
	}
	return w;
}
