extern int d2_CurrentWindowId;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern int d2_DialogButtonAction;
extern int tp_d2_HoveredControl;
extern char d2_WindowMetricsView[];
extern char d2_MenuPlayerSetup[];
extern unsigned char g_7e23e1;
extern unsigned char g_7e23e2;
extern int d2_PlayerCoatOfArms;
extern char d2_PlayerGender;
extern char d2_PlayerFaith;
extern char d2_PlayerFirstName[];
extern char d2_PlayerFamilyName[];
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_AddElementToWindow(int, int, int, int);
int d2_GetWindowListItem(int, int, int);
int d2_CreateGuiWindow(int, char*);
int d2_GetControlValue(int);
void d2_ResetSelectionAndInput(void);
void d2_DestroyForm(int);
int main_RunFrameLoop(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x0053d020 */
unsigned int d2_ShowChoosePlayerDialog(int a0)
{
	int items[8];
	int sel;
	unsigned int changed;
	int win;
	int n;
	int i;
	int slot;
	int id;
	int w3;
	int w4;
	int elementAddress;
	int found;
	int r3;
	int r4;
	char* src;
	char* dst;
	char ch;

	sel = -1;
	changed = 0;
	win = d2_LoadForm(0, 0, "Menu\\CHOOSEPLAYER_NEW");
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 1);
	io_AppendText((char*) (0x1acf), d2_SelectedPlayerName);
	d2_SetForm(win, 2);
	n = (*(int*) (d2_WindowMetricsView + d2_CurrentWindowId * 0x3cc) - 0x20) / 0x30;
	for (i = 0; i < 8; i++) {
		slot = d2_AddElementToWindow((i % n) * 0x30, (i / n) * 0x30, i + 0x59a, d2_CurrentWindowId);
		items[i] = slot;
		((D2_CONTROL_TL*) d2_Controls)[slot].value_058 = 1;
		((D2_CONTROL_TL*) d2_Controls)[slot].value_038 = 0;
		((D2_CONTROL_TL*) d2_Controls)[slot].value_03c = 0;
		((D2_CONTROL_TL*) d2_Controls)[slot].value_060 = 1;
	}
	for (i = 0; i < 8; i++) {
		if (d2_PlayerCoatOfArms == i + 0x59a) {
			slot = items[i];
			((D2_CONTROL_TL*) d2_Controls)[slot].disabled = 1;
			((D2_CONTROL_TL*) d2_Controls)[slot].value_068 = 1;
			((D2_CONTROL_TL*) d2_Controls)[slot].value_060 = 0;
			((D2_CONTROL_TL*) d2_Controls)[slot].value_03c = 0;
		}
	}
	for (i = 0; i < 8; i++) {
		if (((D2_CONTROL_TL*) d2_Controls)[items[i]].disabled == 0) {
			((D2_CONTROL_TL*) d2_Controls)[items[i]].value_038 = 1;
			((D2_CONTROL_TL*) d2_Controls)[items[i]].value_03c = 1;
			sel = items[i];
			break;
		}
	}
	d2_SetForm(win, 3);
	r3 = d2_GetWindowListItem(win, 3, io_AppendText((char*) ((int) "%2mt"), 0x489, 0x489));
	d2_SetForm(win, 4);
	r4 = d2_GetWindowListItem(win, 4, io_AppendText((char*) ((int) "%2mt"), 0x486, 0x486));
	w3 = d2_GetWindowListItem(win, 0, 3);
	w4 = d2_GetWindowListItem(win, 0, 5);
	*(unsigned int*) (d2_BildArgument2 + ((D2_CONTROL_TL*) d2_Controls)[w3].value_088 * 0x160) = 0xc;
	*(unsigned int*) (d2_BildArgument2 + ((D2_CONTROL_TL*) d2_Controls)[w4].value_088 * 0x160) = 0xc;
	if (d2_PlayerFirstName[0]) {
		d2_CreateGuiWindow(w3, d2_PlayerFirstName);
		d2_CreateGuiWindow(w4, d2_PlayerFamilyName);
		for (i = 0; i < 8; i++) {
			if (((D2_CONTROL_TL*) d2_Controls)[items[i]].value_008 == d2_PlayerCoatOfArms) {
				((D2_CONTROL_TL*) d2_Controls)[items[i]].value_038 = 1;
				((D2_CONTROL_TL*) d2_Controls)[items[i]].value_03c = 1;
				sel = items[i];
				break;
			}
		}
	}
	d2_ResetSelectionAndInput();
	id = main_RunFrameLoop((int) d2_ShowChoosePlayerDialog, a0);
	while (id) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			d2_MenuPlayerSetup[0] = 0;
			d2_MenuPlayerSetup[1] = 0;
			d2_MenuPlayerSetup[2] = 0x12;
			*(int*) (d2_MenuPlayerSetup + 4) = ((D2_CONTROL_TL*) d2_Controls)[sel].value_008;
			d2_MenuPlayerSetup[8] = (d2_GetControlValue(r3) + 'w');
			d2_MenuPlayerSetup[9] = (d2_GetControlValue(r4) + 'z');
			src = (char*) d2_GetControlValue(w3);
			dst = d2_PlayerFirstName;
			do {
				ch = *src;
				src++;
				*dst = ch;
				dst++;
			} while (ch);
			src = (char*) d2_GetControlValue(w4);
			dst = d2_PlayerFamilyName;
			do {
				ch = *src;
				src++;
				*dst = ch;
				dst++;
			} while (ch);
			d2_DialogCloseRequested = 1;
			changed = 1;
		} else if (d2_DialogButtonAction >= 0x59a && d2_DialogButtonAction < 0x5a2) {
			for (i = 0; i < 8; i++) {
				elementAddress = (int) &((D2_CONTROL_TL*) d2_Controls)[items[i]];
				found = 0;
				if (elementAddress != tp_d2_HoveredControl) {
					((D2_CONTROL_TL*) d2_Controls)[items[i]].value_038 = 0;
					((D2_CONTROL_TL*) d2_Controls)[items[i]].value_03c = 0;
					((D2_CONTROL_TL*) d2_Controls)[items[i]].value_060 = 1;
				} else {
					sel = items[i];
					found = 1;
				}
			}
			if (!found) {
				((D2_CONTROL_TL*) d2_Controls)[sel].value_038 = 1;
				((D2_CONTROL_TL*) d2_Controls)[sel].value_03c = 1;
			}
		}
		id = main_RunFrameLoop((int) d2_ShowChoosePlayerDialog, a0);
	}
	d2_DestroyForm(win);
	return changed;
}
