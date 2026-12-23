#include "Develop/Units/d2.v1/control_kinds.h"
#define MAX(a, b) ((a) > (b) ? (a) : (b))
extern unsigned int d2_ProgressBarStartTick;
extern int d2_ProgressBarTotalDuration;
void d2_SetElementEnabled(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct {
	char pad0[0xc];
	int w;
	int h;
	char pad14[0x14];
	int* ids;
	int count;
} Screen;
typedef struct {
	char pad0[0x20];
	int kind;
	char pad24[0x2d0];
} Obj2f4;
#include "Develop/client_types.h"
typedef List8c_102cbc8 List8c;

extern char d2_MessageBoxActiveLock;
extern char* d2_CurrentWindow;
#ifndef REBREW_GOLD
#endif
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern List8c_102cbc8 d2_RadioGroupItems[];
#include "Develop/Units/d2.v1/client_dialog_state.h"

int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_CenterDialogWindows(int);
int d2_CreateRadioGroup(int n, ...);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int main_RunFrameLoop(void*, int);
void d2_UpdateRadioGroup(int);
void d2_DestroyForm(int);

/* ADDRESS: GOLD 0x004e53e0 */
/* ADDRESS: GOLDTL 0x004e6e20 */
/* ADDRESS: GOLDDETL 0x004d35c0 */
/* ADDRESS: GOLDDE 0x004e53e0 */
int d2_UpdateProgressBar(int h, int total, int reset)
{
	int pct;
	int v;

	pct = 100;
	if (reset != 0) {
		d2_ProgressBarStartTick = (*(unsigned int*) &gm_GameTicks);
		d2_ProgressBarTotalDuration = total;
		d2_SetElementEnabled(h, 0);
	}
	else {
		v =
			((1.0f -
			  (float) ((*(unsigned int*) &gm_GameTicks) - d2_ProgressBarStartTick) / d2_ProgressBarTotalDuration) *
			 100.0f);
		pct = MAX(v, 0);
	}
	d2_SetElementValue(h, 0, 100, pct);
	return pct;
}

/* ADDRESS: GOLDTL 0x004e6eb0 */
/* ADDRESS: GOLD 0x004e5470 */
/* ADDRESS: GOLDDE 0x004e5470 */
/* ADDRESS: GOLDDETL 0x004d3650 */
int d2_ShowMessageBox(char* text, unsigned int flags)
{
	int mode;
	int result;
	unsigned int start;
	int id;
	int f80;
	int h;
	int me;
	int list;
	int i;
	int k;

	start = (*(unsigned int*) &gm_GameTicks);
	id = -1;
	result = 0;
	if (d2_MessageBoxActiveLock != 0) {
		return 0;
	}
	mode = main_LoopFlags & ~0x38;
	if (flags & 2) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_Autosize");
	}
	else if (flags & 0x10) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	}
	else if (flags & 0x20) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_VERY_BIG");
	}
	else if (flags & 0x100) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_NONE_PERGA");
		d2_SetForm(h, 1);
	}
	else {
		h = d2_LoadForm(0, 0, "misc\\Messagebox");
	}
	if (flags & 8) {
		mode = 0x717c6;
	}
	io_AppendText(text);
	me = d2_CurrentWindowId;
	d2_CenterDialogWindows(h);
	d2_MessageBoxActiveLock = 1;
	list = d2_CreateRadioGroup(0);
#if defined(REBREW_GOLD)
	for (i = 0; i < ((GuiWin*) d2_CurrentWindow)->count; i++) {
		k = ((GuiWin*) d2_CurrentWindow)->list[i];
		if (d2_Controls[k].kind != d2_CONTROL_WINDOW) {
#else
	for (i = 0; i < ((Screen*) d2_CurrentWindow)->count; i++) {
		k = ((Screen*) d2_CurrentWindow)->ids[i];
		if (((D2_CONTROL_TL*) d2_Controls)[k].kind != d2_CONTROL_WINDOW) {
#endif
			d2_AddToRadioGroup(list, k);
		}
	}
	d2_SelectRadioGroup(list, 0);
	d2_SetForm(h, 0);
#if !defined(REBREW_GOLD)
	f80 = flags & 0x80;
	if (f80) {
#else
	if (flags & 0x80) {
#endif
		id = d2_AddWindowValueGauge(
			0x1c,
#if defined(REBREW_GOLD)
			((GuiWin*) d2_CurrentWindow)->height - 0x18,
			((GuiWin*) d2_CurrentWindow)->width - 0x40,
#else
			((Screen*) d2_CurrentWindow)->h - 0x18,
			((Screen*) d2_CurrentWindow)->w - 0x40,
#endif
			0,
			500,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
	while (main_RunFrameLoop(d2_ShowMessageBox, mode) != 0) {
		d2_UpdateRadioGroup(list);
		if (flags & 0x40) {
			d2_BringFormToFront(h);
		}
#if defined(REBREW_GOLD)
		if (d2_DialogButtonAction == 0 && d2_HoveredWindow == me) {
#else
		if (d2_DialogButtonAction == 2 && d2_HoveredWindow == me) {
#endif
			result = d2_RadioGroupItems[list].n + 1;
			d2_DialogCloseRequested = 1;
		}
		else if ((d2_DialogButtonAction == 1 && d2_HoveredWindow == me) || io_LastKeyScancode == 1) {
			result = 0;
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
#if defined(REBREW_GOLD)
		if ((flags & 0x80) && id != -1) {
#else
		if (f80 && id != -1) {
#endif
			d2_SetElementValue(id, 0, 500, (int) ((*(unsigned int*) &gm_GameTicks) - start));
		}
		if ((flags & 4) && (*(unsigned int*) &gm_GameTicks) > start + 500) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_MessageBoxActiveLock = 0;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}
