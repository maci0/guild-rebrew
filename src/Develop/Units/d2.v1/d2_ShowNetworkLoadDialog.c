


extern char g_6a3a80[];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char io_LastKeyScancode;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_DialogButtonAction;

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_GetWindowListItem(int, int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(int (__cdecl*)(void), int);
int __cdecl d2_CreateRadioGroup(int, int, int);
void __cdecl d2_UpdateRadioGroup(int);
void __cdecl d2_ClearRadioGroup(int);
void __cdecl d2_SetFormVisibility(int, int);
void __cdecl d2_DestroyForm(int);
int __cdecl ls_LoadNetworkSaveHeader(void);
int __cdecl d2_ShowServerBrowser(int);

/* ADDRESS: GOLDDE 0x00521820 */
int __cdecl d2_ShowNetworkLoadDialog(void)
{
	int radio_group;
	int join_btn;
	int result;
	int dlg;
	int host_btn;

	result = 0;
	dlg = d2_LoadForm(0, 0, g_6a3a80);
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
			} else if (d2_CurrentElementId == join_btn) {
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
