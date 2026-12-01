#include "Develop/DieGildeAddOn/game/game_data.h"
extern int main_LoopFlags;
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern signed char gm_SelectedMissionIndex;

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_SetForm(int k, int i);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl d2_CreateRadioGroup(int, ...);
void __cdecl d2_SetElementEnabled(int, int);
void __cdecl d2_SelectRadioGroup(int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_UpdateRadioGroup(int);
int __cdecl d2_ChooseMission(int);
void __cdecl d2_ClearRadioGroup(int);
void __cdecl d2_DestroyForm(int);
int __cdecl d2_RunChooseMissionDialog(void);

/* ADDRESS: GOLDTL 0x004b43f0 */
/* ADDRESS: GOLDDE 0x004a26e0 */
int __cdecl d2_RunChooseHistoryLevelDialog(int n)
{
	int b0;
	int b1;
	int b2;
	int b3;
	int b4;
	int b5;
	int b6;
	int list;
	int dlg;
	int base;
	int sel;
	int r;

	r = 0;
	dlg = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	base = io_AppendText((char*) (0x1b9f));
	b0 = d2_GetWindowListItem(dlg, 0, base);
	b1 = d2_GetWindowListItem(dlg, 0, base + 1);
	b2 = d2_GetWindowListItem(dlg, 0, base + 2);
	b3 = d2_GetWindowListItem(dlg, 0, base + 3);
	b4 = d2_GetWindowListItem(dlg, 0, base + 4);
	b5 = d2_GetWindowListItem(dlg, 0, base + 5);
	b6 = d2_GetWindowListItem(dlg, 0, base + 6);
	list = d2_CreateRadioGroup(7, b0, b1, b2, b3, b4, b5, b6);
	sel = 1;
	if (n > 0) {
		d2_SetElementEnabled(b1, 0);
		sel = 2;
	}
	if (n > 1) {
		d2_SetElementEnabled(b2, 0);
		sel++;
	}
	if (n > 2) {
		d2_SetElementEnabled(b3, 0);
		sel++;
	}
	if (n > 3) {
		d2_SetElementEnabled(b4, 0);
		sel++;
	}
	if (n > 4) {
		d2_SetElementEnabled(b5, 0);
		sel = 0;
	}
	d2_SelectRadioGroup(list, sel);
	if (main_RunFrameLoop(d2_RunChooseMissionDialog, main_LoopFlags) != 0) {
		do {
			d2_UpdateRadioGroup(list);
			if (d2_DialogButtonAction == 2) {
				if (d2_CurrentElementId == b6) {
					gm_SelectedMissionIndex = -1;
					r = 0xff;
					d2_DialogCloseRequested = 1;
				} else if (d2_CurrentElementId == b0) {
					gm_SelectedMissionIndex = -1;
					r = 0;
					d2_DialogCloseRequested = 1;
				} else {
					if (d2_CurrentElementId == b1) {
						gm_SelectedMissionIndex = 0;
					} else if (d2_CurrentElementId == b2) {
						gm_SelectedMissionIndex = 1;
					} else if (d2_CurrentElementId == b3) {
						gm_SelectedMissionIndex = 2;
					} else if (d2_CurrentElementId == b4) {
						gm_SelectedMissionIndex = 3;
					} else if (d2_CurrentElementId == b5) {
						gm_SelectedMissionIndex = 4;
					}
					d2_SelectRadioGroup(list, 0);
					r = d2_ChooseMission(gm_SelectedMissionIndex);
					if (r != 0 && r != 0xff) {
						d2_DialogCloseRequested = 1;
					}
				}
			}
		} while (main_RunFrameLoop(d2_RunChooseMissionDialog, main_LoopFlags) != 0);
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(dlg);
	return r;
}
