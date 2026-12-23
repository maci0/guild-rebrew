#include "Develop/Units/d2.v1/control_kinds.h"
typedef struct Ctl {
	char pad0[0x20];
	int f20;
	char pad24[0x2d0];
} Ctl;
/* SIZE 0x2f4 */

/* SIZE 0x30 */

extern char d2_ModalMsgBoxActiveLock;
extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern List8c_102cbc8 d2_RadioGroupItems[];
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"

int d2_LoadForm(D2_COORD, D2_COORD, char*);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_CenterDialogWindows(int);
int d2_CreateRadioGroup(int);
void d2_AddToRadioGroup(int, int);
void d2_SelectRadioGroup(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int main_RunFrameLoop(void*, int);
void d2_UpdateRadioGroup(int);
void d2_BringFormToFront(int);
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
void d2_DestroyForm(int);
/* ADDRESS: GOLDTL 0x00526120 */
/* ADDRESS: GOLD 0x00521180 */
/* ADDRESS: GOLDDE 0x00521150 */
/* ADDRESS: GOLDDETL 0x0050f3e0 */
int d2_ShowModalMessageBox(char* text, int flags)
{
	int wait;
	int result;
	unsigned int start;
	int timer;
#if !defined(REBREW_GOLD)
	int bar;
#endif
	int dlg;
	int list;
	int screen;
	int i;
	int id;

	start = (*(unsigned int*) &gm_GameTicks);
	timer = -1;
	result = 0;
	if (d2_ModalMsgBoxActiveLock != 0) {
		return 0;
	}
	wait = main_LoopFlags & ~0x38;
	if (flags & 2) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_Autosize");
	}
	else if (flags & 0x10) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	}
	else if (flags & 0x20) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_VERY_BIG");
	}
	else if (flags & 0x100) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_NONE_PERGA");
		d2_SetForm(dlg, 1);
	}
	else {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox");
	}
	if (flags & 8) {
		wait = 0x717c6;
	}
	io_AppendText(text);
	screen = d2_CurrentWindowId;
	d2_CenterDialogWindows(dlg);
	d2_ModalMsgBoxActiveLock = 1;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < ((D2_GUI_WINDOW*) d2_CurrentWindow)->control_count; i++) {
		id = ((D2_GUI_WINDOW*) d2_CurrentWindow)->control_ids[i];
		if (((D2_GUI_CONTROL*) d2_Controls)[id].kind != d2_CONTROL_WINDOW) {
			d2_AddToRadioGroup(list, id);
		}
	}
	d2_SelectRadioGroup(list, 0);
	d2_SetForm(dlg, 0);
#if defined(REBREW_GOLD)
	if (flags & 0x80) {
		timer = d2_AddWindowValueGauge(
			0x1c,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->height - 0x18,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->width - 0x40,
			0,
			0x1f4,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
#else
	bar = flags & 0x80;
	if (bar) {
		timer = d2_AddWindowValueGauge(
			0x1c,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->height - 0x18,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->width - 0x40,
			0,
			0x1f4,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
#endif
	while (main_RunFrameLoop((void*) d2_ShowModalMessageBox, wait) != 0) {
		d2_UpdateRadioGroup(list);
		if (flags & 0x40) {
			d2_BringFormToFront(dlg);
		}
		if (d2_DialogButtonAction == D2_ACTION_CONFIRM && d2_HoveredWindow == screen) {
			result = ((int*) d2_RadioGroupItems)[list * 35] + 1;
			d2_DialogCloseRequested = 1;
		}
		else if ((d2_DialogButtonAction == 1 && d2_HoveredWindow == screen) || io_LastKeyScancode == 1) {
			result = 0;
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
#if defined(REBREW_GOLD)
		if ((flags & 0x80) && timer != -1) {
#else
		if (bar && timer != -1) {
#endif
			d2_SetElementValue(timer, 0, 0x1f4, (int) ((*(unsigned int*) &gm_GameTicks) - start));
		}
		if ((flags & 4) && (*(unsigned int*) &gm_GameTicks) > start + 0x1f4) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_ModalMsgBoxActiveLock = 0;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(dlg);
	return result;
}
