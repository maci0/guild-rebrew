#include "Develop/Units/d2.v1/control_kinds.h"
/* SIZE 0x30 */

typedef struct {
	char pad0[0x20];
	int kind;
	char pad24[0x2d0];
} Obj2f4;
/* SIZE 0x2f4 */

#include "Develop/client_types.h"
typedef List8c_102cbc8 List8c;
/* SIZE 0x8c */

extern char d2_GreenMsgBoxActiveLock;
extern char* d2_CurrentWindow;
extern List8c_102cbc8 d2_RadioGroupItems[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"

int d2_LoadForm(D2_COORD, D2_COORD, char*);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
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

/* ADDRESS: GOLD 0x00521440 */
/* ADDRESS: GOLDDE 0x00521410 */
/* ADDRESS: GOLDDETL 0x0050f690 */
int d2_ShowGreenMessageBox(char* title, char* text, unsigned int flags)
{
	int mode;
	int h;
	int result;
	unsigned int start;
	int id;
	int f80;
	int list;
	int i;
	int k;

	start = (*(unsigned int*) &gm_GameTicks);
	id = -1;
	result = 0;
	if (d2_GreenMsgBoxActiveLock != 0) {
		return 0;
	}
	mode = main_LoopFlags & ~0x38;
	h = d2_LoadForm(0, 0, "misc\\MessageBoxGreen");
	if (flags & 8) {
		mode = 0x717c6;
	}
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	if (title != 0) {
		io_AppendText(title);
	}
	d2_SetForm(h, 2);
	io_AppendText(text);
	d2_CenterDialogWindows(h);
	d2_GreenMsgBoxActiveLock = 1;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < ((D2_GUI_WINDOW*) d2_CurrentWindow)->control_count; i++) {
		k = ((D2_GUI_WINDOW*) d2_CurrentWindow)->control_ids[i];
		if (((D2_GUI_CONTROL*) d2_Controls)[k].kind != d2_CONTROL_WINDOW) {
			d2_AddToRadioGroup(list, k);
		}
	}
	d2_SelectRadioGroup(list, 0);
	d2_SetForm(h, 0);
	f80 = flags & 0x80;
	if (f80) {
		id = d2_AddWindowValueGauge(
			0x1c,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->height - 0x18,
			((D2_GUI_WINDOW*) d2_CurrentWindow)->width - 0x40,
			0,
			500,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
	while (main_RunFrameLoop(d2_ShowGreenMessageBox, mode) != 0) {
		d2_UpdateRadioGroup(list);
		if (flags & 0x40) {
			d2_BringFormToFront(h);
		}
		if (d2_DialogButtonAction != D2_ACTION_CONFIRM) {
			if (d2_DialogButtonAction == 1 || io_LastKeyScancode == 1) {
				d2_DialogCloseRequested = 1;
				result = 0;
			}
		}
		else {
			d2_DialogCloseRequested = 1;
			result = d2_RadioGroupItems[list].n + 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (f80 && id != -1) {
			d2_SetElementValue(id, 0, 500, (int) ((*(unsigned int*) &gm_GameTicks) - start));
		}
		if ((flags & 4) && (*(unsigned int*) &gm_GameTicks) > start + 500) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_GreenMsgBoxActiveLock = 0;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}
