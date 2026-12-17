#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_ClearWindowChildren(int, int);

#if defined(REBREW_GOLD)
/* Selects form stage `stage` and clears its window. With a text stage other than -1, fills it,
 * adds scroll buttons and returns 0; otherwise returns the window's previous scroll limit. */
void d2_AddWindowScrollButtons(int, int, int, int, int);
extern char g_f8f368[];
/* ADDRESS: GOLD 0x005c0020 */
int d2_ClearAndScrollSubform(int form, int stage, int textStage)
{
	int w;
	int win;

	d2_SetForm(form, stage);
	w = *(int*) (g_f8f368 + d2_CurrentWindowId * 0x3c4);
	io_AppendText("$C");
	d2_ClearWindowChildren(d2_CurrentWindowId, 1);
	if (textStage != -1) {
		win = d2_CurrentWindowId;
		*(int*) (g_f8f368 + d2_CurrentWindowId * 0x3c4) = 0;
		d2_SetForm(form, textStage);
		io_AppendText("$C");
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, win, 0x767);
		d2_SetForm(form, stage);
		return 0;
	}
	return w;
}
#else
extern char g_1016198[];
extern char s_6811b0[];

/* ADDRESS: GOLDDETL 0x005adcd0 */
int d2_ClearAndScrollSubform(int dlg, int sel, int alt)
{
	int prev;
	int old;

	d2_SetForm(dlg, sel);
	prev = ((int (*)[243]) g_1016198)[d2_CurrentWindowId][0];
	io_AppendText(s_6811b0);
	d2_ClearWindowChildren(d2_CurrentWindowId, 1);
	if (alt != -1) {
		((int (*)[243]) g_1016198)[d2_CurrentWindowId][0] = 0;
		old = d2_CurrentWindowId;
		d2_SetForm(dlg, alt);
		io_AppendText(s_6811b0);
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, old, 0x767);
		d2_SetForm(dlg, sel);
		return 0;
	}
	return prev;
}
#endif
