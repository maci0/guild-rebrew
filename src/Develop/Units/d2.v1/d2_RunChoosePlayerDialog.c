#include "Develop/Units/d2.v1/d2_gui.h"

#include <stdlib.h>
#include <string.h>
#include <windows.h>
extern int tp_d2_HoveredControl;
extern int g_14abe74;
extern int g_14abe78;
extern int g_14abe80;
extern int g_14abe84;
#ifndef REBREW_GOLD
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char io_LastKeyScancode;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/vfs/vfs.h"
/* Absolute-address store: it may alias d2_DialogButtonAction, so the dialog loop
 * reloads that global as native does instead of caching it in a register.
 * Gold keeps the symbol, where the absolute store lowers the match. */
#if defined(REBREW_GOLDDETL)
#define d2_DialogCloseRequested (*(int*) 0x0071d770)
#elif !defined(REBREW_GOLD)
#define d2_DialogCloseRequested (*(int*) 0x00774654)
#endif

extern char io_GameIniPath[];
extern char d2_PlayerFirstName[];
extern char d2_PlayerFamilyName[];
extern int d2_PlayerCoatOfArms;
extern char d2_PlayerGender;
extern char d2_PlayerFaith;
extern unsigned char g_7e23e1;
extern unsigned char g_7e23e2;
extern char d2_MenuPlayerSetup[];

extern char s_6a1e4c[]; /* "Network" */
extern char s_6a1e54[]; /* "Name" */
extern char s_6a1e3c[]; /* "Familienname" */
extern char s_6a401c[]; /* "Vorname" */
extern char s_6a4010[]; /* "Nachname" */
extern char s_6a4008[]; /* "Wappen" */
extern char s_6a3ffc[]; /* "Geschlecht" */
extern char s_6a3ff4[]; /* "Glauben" */
extern char s_6a3fe0[]; /* "Menu\\CHOOSEPLAYER" */

int d2_CreateRadioGroup(int, ...);
void d2_UpdateRadioGroup(int);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
#if defined(REBREW_GOLD)
int d2_GetControlValue(int);
#else
char* d2_GetControlValue(int);
#endif
void d2_SetSlotVisibility(int, int);
int d2_GetWindowListItem(int, int, int);
void d2_SetElementValue(int, ...);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
#if defined(REBREW_GOLD)
void d2_CreateButtonRow(int, int, int*, int, ...);
#else
int d2_CreateButtonRow(int, int, int*, int, int, int);
#endif
int main_RunFrameLoop(int (*)(void), int);

#if defined(REBREW_GOLD)
void d2_CenterTopLevelWindows(int);
void d2_FreeWindowSlot(int);
void d2_ApplyElementEnabled(int, int);
void d2_SetBildArgument(int, int);
void d2_SelectControl(int);
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_SetSlotVisibility d2_ApplyElementEnabled
extern char io_GameIniPath[];
extern char d2_MenuPlayerSetup[];
extern char str_Network[8];
extern char str_Name[5];
extern char str_Familienname[13];
#define d2_PlayerFirstName (d2_MenuPlayerSetup + 0x0a)
#define d2_PlayerFamilyName (d2_MenuPlayerSetup + 0x2a)
#define d2_PlayerCoatOfArms (*(int*) (d2_MenuPlayerSetup + 0x04))
#define d2_PlayerGender (d2_MenuPlayerSetup[0x08])
#define d2_PlayerFaith (d2_MenuPlayerSetup[0x09])
#define g_7e23e1 (*(unsigned char*) (d2_MenuPlayerSetup + 1))
#define g_7e23e2 (*(unsigned char*) (d2_MenuPlayerSetup + 2))
#define s_6a1e4c str_Network
#define s_6a1e54 str_Name
#define s_6a1e3c str_Familienname
#define s_6a401c ((char*) 0x625108)
#define s_6a4010 ((char*) 0x6250fc)
#define s_6a4008 ((char*) 0x6250f4)
#define s_6a3ffc ((char*) 0x6250e8)
#define s_6a3ff4 ((char*) 0x6250e0)
#define s_6a3fe0 ((char*) 0x6250cc)
#define PLAYER_WINDOW_EXTENT (*(short*) (0xf8f128 + d2_CurrentWindowId * 0x3c4))
#define PLAYER_CONTROL_ADDRESS(id) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[id])
#define PLAYER_CONTROL_VISIBLE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_048)
#define PLAYER_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_028)
#define PLAYER_CONTROL_STATE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_02c)
#define PLAYER_CONTROL_DIRTY(id) (*(int*) (PLAYER_CONTROL_ADDRESS(id) + 0x50))
#define PLAYER_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].flags_1c0)
#define PLAYER_CONTROL_RESOURCE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].resource_id)
#define PLAYER_CONTROL_STRING(id) ((char*) d2_GetControlValue(id))
#else
#define PLAYER_WINDOW_EXTENT (*(int*) (d2_CurrentWindowId * 0x3cc + PLAYER_WINDOW_HEIGHT))
#define PLAYER_CONTROL_ADDRESS(id) ((char*) &((D2_CONTROL_TL*) d2_Controls)[id])
#define PLAYER_CONTROL_VISIBLE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_058)
#define PLAYER_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_038)
#define PLAYER_CONTROL_STATE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_03c)
#define PLAYER_CONTROL_DIRTY(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_060)
#define PLAYER_CONTROL_FLAGS(id) (((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0)
#define PLAYER_CONTROL_RESOURCE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_008)
#define PLAYER_CONTROL_STRING(id) d2_GetControlValue(id)
#endif

#if defined(REBREW_GOLD)
#define PLAYER_RADIO_SELECTED 0xfa5aa8
#define PLAYER_RADIO_IDS 0xfa5aac
#elif defined(REBREW_GOLDDETL)
#define PLAYER_WINDOW_HEIGHT 0xfbb3ac
#define PLAYER_RADIO_SELECTED 0xfd2028
#define PLAYER_RADIO_IDS 0xfd202c
#else
#define PLAYER_WINDOW_HEIGHT 0x1015f4c
#define PLAYER_RADIO_SELECTED 0x102cbc8
#define PLAYER_RADIO_IDS 0x102cbcc
#endif
/* ADDRESS: GOLDTL 0x0053d490 */
/* ADDRESS: GOLDDETL 0x00524730 */
int d2_RunChoosePlayerDialog(int a0, int a1)
{
	int list;
	int dlg;
	int firstNameField;
	int surnameField;
	int result;
	int faith_group;
	int gender_group;
	int gender_button_ids[2];
	int faith_button_ids[2];
	int close_button_id;
	int i;
	int j;
	int n;
	int id;
	int rows;
	int faith_row_ids[2];
	int gender_row_ids[2];
	int coat_element_ids[8];
	int wizard_step;
	unsigned char redraw;
	char itoa_buf[0x30];
	char buf[0x100];

	redraw = 1;
	result = 0;
	i = 0;
	list = 0;
	wizard_step = 0;
	GetPrivateProfileStringA(s_6a1e4c, s_6a1e54, s_6a401c, d2_PlayerFirstName, 0x20, io_GameIniPath);
	GetPrivateProfileStringA(s_6a1e4c, s_6a1e3c, s_6a4010, d2_PlayerFamilyName, 0x20, io_GameIniPath);
	d2_PlayerCoatOfArms = GetPrivateProfileIntA(s_6a1e4c, s_6a4008, 0, io_GameIniPath) + 0x59a;
	d2_PlayerGender = GetPrivateProfileIntA(s_6a1e4c, s_6a3ffc, 0, io_GameIniPath);
	d2_PlayerFaith = GetPrivateProfileIntA(s_6a1e4c, s_6a3ff4, 0, io_GameIniPath);
	dlg = d2_LoadForm(0, 0, s_6a3fe0);
	d2_CenterDialogWindows(dlg);
	txt_GetCitySelectInfo(d2_SelectedPlayerName, buf);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1acf), buf);
	firstNameField = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1ad0), 0x1ad2));
	d2_SetForm(dlg, 2);
	surnameField = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x1ad1), 0x1ad3));
	d2_SetForm(dlg, 3);
	io_AppendText((char*) (0x1ad4));
	d2_CreateButtonRow(d2_CurrentWindowId, 0x1c, gender_row_ids, 2, g_14abe74, g_14abe78);
	gender_button_ids[0] = gender_row_ids[0];
	gender_button_ids[1] = gender_row_ids[1];
	d2_SetForm(dlg, 4);
	io_AppendText((char*) (0x1ad7));
	d2_CreateButtonRow(d2_CurrentWindowId, 0x1c, faith_row_ids, 2, g_14abe80, g_14abe84);
	faith_button_ids[0] = faith_row_ids[0];
	faith_button_ids[1] = faith_row_ids[1];
	d2_SetForm(dlg, 5);
	io_AppendText((char*) (0x1adb));
	rows = (PLAYER_WINDOW_EXTENT - 0x20) / 0x30;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < 8; i++) {
		id = d2_AddElementToWindow((i % rows) * 0x30 + 0x50, (i / rows) * 0x30 + 0x20, i + 0x59a, d2_CurrentWindowId);
		coat_element_ids[i] = id;
		PLAYER_CONTROL_VISIBLE(id) = 1;
		PLAYER_CONTROL_VALUE(id) = 0;
		PLAYER_CONTROL_STATE(id) = 0;
		PLAYER_CONTROL_DIRTY(id) = 1;
		PLAYER_CONTROL_FLAGS(id) = 3;
		d2_AddToRadioGroup(list, id);
	}
	d2_SetForm(dlg, 6);
	close_button_id = d2_GetWindowListItem(dlg, 6, io_AppendText((char*) (0x7e)));
	d2_SetElementValue(firstNameField, d2_PlayerFirstName);
	d2_SetElementValue(surnameField, d2_PlayerFamilyName);
	for (j = 0; j < 8; j++) {
		if (PLAYER_CONTROL_RESOURCE(coat_element_ids[j]) == d2_PlayerCoatOfArms) {
			d2_SelectRadioGroup(list, j);
			break;
		}
	}
	d2_SetBildArgument(firstNameField, 0xc);
	d2_SetBildArgument(surnameField, 0xc);
	gender_group = d2_CreateRadioGroup(2, gender_button_ids[0], gender_button_ids[1]);
	d2_SelectRadioGroup(gender_group, *(int*) &d2_PlayerGender & 0xff);
	faith_group = d2_CreateRadioGroup(2, faith_button_ids[0], faith_button_ids[1]);
	d2_SelectRadioGroup(faith_group, (unsigned char) d2_PlayerFaith);
	d2_ResetSelectionAndInput();
	io_LastKeyScancode = 0;
	for (;;) {
		if (io_RightButtonReleased != 0 || (d2_DialogButtonAction != -1 && d2_CurrentElementId == close_button_id) ||
			io_LastKeyScancode == 1) {
			if (wizard_step == 0 && a1 == 0) {
				d2_DialogCloseRequested = 1;
			}
			else {
				wizard_step--;
				redraw = 1;
			}
		}
		if (redraw != 0) {
			for (i = 0; i < 5; i++) {
				id = d2_GetWindowListItem(dlg, 0, i);
				if (i <= wizard_step) {
					d2_SetSlotVisibility(id, 1);
				}
				else {
					d2_SetSlotVisibility(id, 0);
				}
			}
			if (wizard_step == 0) {
				d2_SelectControl(firstNameField);
			}
			else if (wizard_step == 1) {
				d2_SelectControl(surnameField);
			}
			redraw = 0;
		}
		if (wizard_step == 0) {
			if (io_LastKeyScancode == 0x1c) {
				strcpy(d2_PlayerFirstName, PLAYER_CONTROL_STRING(firstNameField));
				wizard_step = 1;
				redraw = 1;
				io_LastKeyScancode = 0;
			}
		}
		else if (wizard_step == 1) {
			if (io_LastKeyScancode == 0x1c) {
				strcpy(d2_PlayerFamilyName, PLAYER_CONTROL_STRING(surnameField));
				wizard_step = 2;
				redraw = 1;
				io_LastKeyScancode = 0;
			}
		}
		else if (wizard_step == 2) {
			d2_UpdateRadioGroup(gender_group);
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == gender_button_ids[0]) {
					d2_PlayerGender = 0;
					wizard_step = 3;
					redraw = 1;
				}
				else if (d2_CurrentElementId == gender_button_ids[1]) {
					d2_PlayerGender = 1;
					wizard_step = 3;
					redraw = 1;
				}
			}
		}
		else if (wizard_step == 3) {
			d2_UpdateRadioGroup(faith_group);
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == faith_button_ids[1]) {
					d2_PlayerFaith = 1;
					wizard_step = 4;
					redraw = 1;
				}
				else if (d2_CurrentElementId == faith_button_ids[0]) {
					d2_PlayerFaith = 0;
					wizard_step = 4;
					redraw = 1;
				}
			}
		}
		else if (wizard_step == 4) {
			d2_UpdateRadioGroup(list);
			if (io_LastKeyScancode == 0x1c) {
				wizard_step = 5;
				redraw = 1;
			}
			if (0x59a <= d2_DialogButtonAction && d2_DialogButtonAction < 0x5a2) {
				for (j = 0; j < 8; j++) {
					n = coat_element_ids[j];
					if (PLAYER_CONTROL_ADDRESS(n) != (char*) tp_d2_HoveredControl) {
						PLAYER_CONTROL_VALUE(n) = 0;
						PLAYER_CONTROL_STATE(n) = 0;
						PLAYER_CONTROL_DIRTY(n) = 1;
					}
				}
				wizard_step++;
			}
		}
		else if (wizard_step == 5) {
			d2_MenuPlayerSetup[0] = 0;
			g_7e23e1 = 0;
			g_7e23e2 = 0x12;
			n = PLAYER_CONTROL_RESOURCE(
				*(int*) (((list * 8 - list) * 5 + *(int*) (list * 0x8c + PLAYER_RADIO_SELECTED)) * 4 + PLAYER_RADIO_IDS)
			);
			id = *(int*) &d2_MenuPlayerSetup[0];
			d2_PlayerCoatOfArms = n;
			if ((char) id != -1) {
				result = a1;
			}
			result = 1;
			d2_DialogCloseRequested = 1;
		}
		if (main_RunFrameLoop((int (*)(void)) d2_RunChoosePlayerDialog, a0) != 0) {
			continue;
		}
		d2_ClearRadioGroup(gender_group);
		d2_ClearRadioGroup(faith_group);
		d2_ClearRadioGroup(list);
		d2_DestroyForm(dlg);
		WritePrivateProfileStringA(s_6a1e4c, s_6a1e54, d2_PlayerFirstName, io_GameIniPath);
		WritePrivateProfileStringA(s_6a1e4c, s_6a1e3c, d2_PlayerFamilyName, io_GameIniPath);
		itoa(d2_PlayerCoatOfArms - 0x59a, itoa_buf, 10);
		WritePrivateProfileStringA(s_6a1e4c, s_6a4008, itoa_buf, io_GameIniPath);
		itoa(*(int*) &d2_PlayerGender & 0xff, itoa_buf, 10);
		WritePrivateProfileStringA(s_6a1e4c, s_6a3ffc, itoa_buf, io_GameIniPath);
		itoa((unsigned char) d2_PlayerFaith, itoa_buf, 10);
		WritePrivateProfileStringA(s_6a1e4c, s_6a3ff4, itoa_buf, io_GameIniPath);
		return result;
	}
}
#if !defined(REBREW_GOLD)
#undef d2_DialogCloseRequested
#endif
