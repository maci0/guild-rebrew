/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
signed char gm_SelectedMissionIndex = 254;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_CreateRadioGroup(int, ...);
int main_RunFrameLoop(void*, int);
void d2_UpdateRadioGroup(int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x004b41b0 */
/* ADDRESS: GOLDDETL 0x004a24a0 */
int d2_RunChooseMissionDialog(void)
{
	int b1;
	int b2;
	int b3;
	int b4;
	int b6;
	int b5;
	int result;
	int h;
	int t;
	int b0;
	int lst;
	int x;

	result = 0;
	b6 = -1;
	h = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	t = io_AppendText((char*) (0x1ac5), 0x1ac7, 0x1ac8, 0x1ac9, 0x1aca, 0x1acb, 0x1acc);
	b0 = d2_GetWindowListItem(h, 0, t);
	b1 = d2_GetWindowListItem(h, 0, t + 1);
	b2 = d2_GetWindowListItem(h, 0, t + 2);
	b3 = d2_GetWindowListItem(h, 0, t + 3);
	b4 = d2_GetWindowListItem(h, 0, t + 4);
	b5 = d2_GetWindowListItem(h, 0, t + 5);
	if (gm_PlayerCount > 1) {
		b6 = d2_GetWindowListItem(h, 0, io_AppendText("%it[%s]", 2, 0x1acd));
	}
	lst = d2_CreateRadioGroup(6, b0, b1, b2, b3, b4, b5);
	d2_SelectRadioGroup(lst, 0);
	d2_AddToRadioGroup(lst, d2_GetWindowListItem(h, 0, io_AppendText((char*) (0x7e))));
	while (main_RunFrameLoop(d2_RunChooseMissionDialog, main_LoopFlags) != 0) {
		d2_UpdateRadioGroup(lst);
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1 || d2_DialogButtonAction == 1) {
			result = 0xff;
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			x = d2_CurrentElementId;
			if (x == b0) {
				gm_SelectedMissionIndex = -1;
				result = 0;
			}
			else {
				if (x == b1) {
					gm_SelectedMissionIndex = 0;
				}
				else if (x == b2) {
					gm_SelectedMissionIndex = 1;
				}
				else if (x == b3) {
					gm_SelectedMissionIndex = 2;
				}
				else if (x == b4) {
					gm_SelectedMissionIndex = 3;
				}
				else if (x == b5) {
					gm_SelectedMissionIndex = 4;
				}
				else if (x == b6) {
					gm_SelectedMissionIndex = 5;
				}
				d2_SelectRadioGroup(lst, 0);
				result = d2_ChooseMission(gm_SelectedMissionIndex);
			}
			if (result != 0xff) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d2_ClearRadioGroup(lst);
	d2_DestroyForm(h);
	return result;
}
