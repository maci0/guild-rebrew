/* clang-format off */
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char str_Menu_CHOOSENETWORK[];
/* clang-format off */
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_GetWindowListItem(int, int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(int (*)(void), int);
int d2_CreateRadioGroup(int n, ...);
void d2_UpdateRadioGroup(int);
void d2_SetFormVisibility(int, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x00521820 */
/* ADDRESS: GOLDDE 0x00533470 */
int d2_ShowNetworkLoadDialog(void)
{
	int radio_group;
	int join_btn;
	int result;
	int dlg;
	int host_btn;

	result = 0;
	dlg = d2_LoadForm(0, 0, str_Menu_CHOOSENETWORK);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	io_AppendText((char*) (0x1ca5));
	host_btn = d2_GetWindowListItem(dlg, 0, io_AppendText((char*) (0x1ca9)));
	join_btn = d2_GetWindowListItem(dlg, 0, io_AppendText((char*) (0x1caa)));
	radio_group = d2_CreateRadioGroup(2, host_btn, join_btn);
	while (main_RunFrameLoop(d2_ShowNetworkLoadDialog, 0x24087) != 0) {
		d2_UpdateRadioGroup(radio_group);
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
			result = 0;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == host_btn) {
				d2_SetFormVisibility(dlg, 0);
				if (ls_LoadNetworkSaveHeader() != 0) {
					d2_DialogCloseRequested = 1;
					result = 1;
				}
				d2_SetFormVisibility(dlg, 1);
			}
			else if (d2_CurrentElementId == join_btn) {
				d2_SetFormVisibility(dlg, 0);
				if (d2_ShowServerBrowser(1) != 0) {
					d2_DialogCloseRequested = 1;
					result = 1;
				}
				d2_SetFormVisibility(dlg, 1);
			}
		}
	}
	d2_ClearRadioGroup(radio_group);
	d2_DestroyForm(dlg);
	return result;
}
