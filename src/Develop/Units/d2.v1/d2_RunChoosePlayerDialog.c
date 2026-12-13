#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"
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
extern char io_GameIniPath[];
extern char d2_PlayerFirstName[];
extern char d2_PlayerFamilyName[];
extern int d2_PlayerCoatOfArms;
extern char d2_PlayerGender;
extern char d2_PlayerFaith; extern unsigned char g_7e23e1; extern unsigned char g_7e23e2;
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
void d2_CreateGuiWindow(int, ...);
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
#define d2_CreateGuiWindow d2_SetElementValue
#define d2_CreateRadioGroup ((int (*)(int, ...))0x46c480)
#define itoa ((char* (*)(int, char*, int))0x5e5814)
#define d2_DialogButtonAction (*(int*)0xf8a668)
#define d2_DialogCloseRequested (*(int*)0x6f22a0)
#define d2_CurrentWindowId (*(int*)0x6ed938)
#define d2_CurrentElementId (*(int*)0x5fe710)
#define d2_Controls (*(char**)0xf8f080)
#define tp_d2_HoveredControl (*(int*)0xf8a670)
#define io_LastKeyScancode (*(char*)0x1468410)
#define io_RightButtonReleased (*(int*)0x14673a0)
#define g_14abe74 (*(int*)0x1440d14)
#define g_14abe78 (*(int*)0x1440d18)
#define g_14abe80 (*(int*)0x1440d20)
#define g_14abe84 (*(int*)0x1440d24)
#define io_GameIniPath ((char*)0x75e480)
#define d2_PlayerFirstName ((char*)0x75e5aa)
#define d2_PlayerFamilyName ((char*)0x75e5ca)
#define d2_PlayerCoatOfArms (*(int*)0x75e5a4)
#define d2_PlayerGender (*(char*)0x75e5a8)
#define d2_PlayerFaith (*(char*)0x75e5a9)
#define d2_MenuPlayerSetup ((char*)0x75e5a0)
#define g_7e23e1 (*(unsigned char*)0x75e5a1)
#define g_7e23e2 (*(unsigned char*)0x75e5a2)
#define d2_SelectedPlayerName ((char*)0x75dec0)
#define s_6a1e4c ((char*)0x623110)
#define s_6a1e54 ((char*)0x623118)
#define s_6a1e3c ((char*)0x623100)
#define s_6a401c ((char*)0x625108)
#define s_6a4010 ((char*)0x6250fc)
#define s_6a4008 ((char*)0x6250f4)
#define s_6a3ffc ((char*)0x6250e8)
#define s_6a3ff4 ((char*)0x6250e0)
#define s_6a3fe0 ((char*)0x6250cc)
#define PLAYER_WINDOW_EXTENT (*(short*)(0xf8f128 + d2_CurrentWindowId * 0x3c4))
#define PLAYER_CONTROL_ADDRESS(id) ((char*)&((D2_CONTROL_GOLD*)d2_Controls)[id])
#define PLAYER_CONTROL_VISIBLE(id) (((D2_CONTROL_GOLD*)d2_Controls)[id].value_048)
#define PLAYER_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*)d2_Controls)[id].value_028)
#define PLAYER_CONTROL_STATE(id) (((D2_CONTROL_GOLD*)d2_Controls)[id].value_02c)
#define PLAYER_CONTROL_DIRTY(id) (*(int*)(PLAYER_CONTROL_ADDRESS(id) + 0x50))
#define PLAYER_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*)d2_Controls)[id].flags_1c0)
#define PLAYER_CONTROL_RESOURCE(id) (((D2_CONTROL_GOLD*)d2_Controls)[id].resource_id)
#define PLAYER_CONTROL_STRING(id) ((char*)d2_GetControlValue(id))
#else
#define PLAYER_WINDOW_EXTENT (*(int*)(d2_CurrentWindowId * 0x3cc + PLAYER_WINDOW_HEIGHT))
#define PLAYER_CONTROL_ADDRESS(id) ((char*)&((D2_CONTROL_TL*)d2_Controls)[id])
#define PLAYER_CONTROL_VISIBLE(id) (((D2_CONTROL_TL*)d2_Controls)[id].value_058)
#define PLAYER_CONTROL_VALUE(id) (((D2_CONTROL_TL*)d2_Controls)[id].value_038)
#define PLAYER_CONTROL_STATE(id) (((D2_CONTROL_TL*)d2_Controls)[id].value_03c)
#define PLAYER_CONTROL_DIRTY(id) (((D2_CONTROL_TL*)d2_Controls)[id].value_060)
#define PLAYER_CONTROL_FLAGS(id) (((D2_CONTROL_TL*)d2_Controls)[id].flags_1d0)
#define PLAYER_CONTROL_RESOURCE(id) (((D2_CONTROL_TL*)d2_Controls)[id].value_008)
#define PLAYER_CONTROL_STRING(id) d2_GetControlValue(id)
#endif

#if defined(REBREW_GOLD)
#define PLAYER_RADIO_SELECTED 0xfa5aa8
#define PLAYER_RADIO_IDS 0xfa5aac
#elif defined(REBREW_GOLDDE)
#define PLAYER_WINDOW_HEIGHT 0xfbb3ac
#define PLAYER_RADIO_SELECTED 0xfd2028
#define PLAYER_RADIO_IDS 0xfd202c
#else
#define PLAYER_WINDOW_HEIGHT 0x1015f4c
#define PLAYER_RADIO_SELECTED 0x102cbc8
#define PLAYER_RADIO_IDS 0x102cbcc
#endif
/* ADDRESS: GOLDTL 0x0053d490 */
/* ADDRESS: GOLDDE 0x00524730 */
int d2_RunChoosePlayerDialog(int a0, int a1)
{
	int list;
	int glyphs;
	int dlg;
	int firstNameField;
	int surnameField;
	int result;
	int list2;
	int list1;
	int s1[2];
	int s2[2];
	int v27;
	int i;
	int j;
	int n;
	int id;
	int rows;
	int v11b[2];
	int v11[2];
	int sel[8];
	int v9;
	unsigned char redraw;
	char itoa_buf[0x30];
	char buf[0x100];

	redraw = 1;
	result = 0;
	i = 0;
	list = 0;
	v9 = 0;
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
	d2_CreateButtonRow(d2_CurrentWindowId, 0x1c, v11, 2, g_14abe74, g_14abe78);
	s1[0] = v11[0];
	s1[1] = v11[1];
	d2_SetForm(dlg, 4);
	io_AppendText((char*) (0x1ad7));
	d2_CreateButtonRow(d2_CurrentWindowId, 0x1c, v11b, 2, g_14abe80, g_14abe84);
	s2[0] = v11b[0];
	s2[1] = v11b[1];
	d2_SetForm(dlg, 5);
	io_AppendText((char*) (0x1adb));
	rows = (PLAYER_WINDOW_EXTENT - 0x20) / 0x30;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < 8; i++) {
		id = d2_AddElementToWindow((i % rows) * 0x30 + 0x50, (i / rows) * 0x30 + 0x20, i + 0x59a, d2_CurrentWindowId);
		sel[i] = id;
		PLAYER_CONTROL_VISIBLE(id) = 1;
		PLAYER_CONTROL_VALUE(id) = 0;
		PLAYER_CONTROL_STATE(id) = 0;
		PLAYER_CONTROL_DIRTY(id) = 1;
		PLAYER_CONTROL_FLAGS(id) = 3;
		d2_AddToRadioGroup(list, id);
	}
	d2_SetForm(dlg, 6);
	v27 = d2_GetWindowListItem(dlg, 6, io_AppendText((char*) (0x7e)));
	d2_CreateGuiWindow(firstNameField, d2_PlayerFirstName);
	d2_CreateGuiWindow(surnameField, d2_PlayerFamilyName);
	for (j = 0; j < 8; j++) {
		if (PLAYER_CONTROL_RESOURCE(sel[j]) == d2_PlayerCoatOfArms) {
			d2_SelectRadioGroup(list, j);
			break;
		}
	}
	d2_SetBildArgument(firstNameField, 0xc);
	d2_SetBildArgument(surnameField, 0xc);
	list1 = d2_CreateRadioGroup(2, s1[0], s1[1]);
	d2_SelectRadioGroup(list1, *(int*) &d2_PlayerGender & 0xff);
	list2 = d2_CreateRadioGroup(2, s2[0], s2[1]);
	d2_SelectRadioGroup(list2, (unsigned char) d2_PlayerFaith);
	d2_ResetSelectionAndInput();
	io_LastKeyScancode = 0;
	for (;;) {
		if (io_RightButtonReleased != 0 || (d2_DialogButtonAction != -1 && d2_CurrentElementId == v27) ||
			io_LastKeyScancode == 1) {
			if (v9 == 0 && a1 == 0) {
				d2_DialogCloseRequested = 1;
			}
			else {
				v9--;
				redraw = 1;
			}
		}
		if (redraw != 0) {
			for (i = 0; i < 5; i++) {
				id = d2_GetWindowListItem(dlg, 0, i);
				if (i <= v9) {
					d2_SetSlotVisibility(id, 1);
				}
				else {
					d2_SetSlotVisibility(id, 0);
				}
			}
			if (v9 == 0) {
				d2_SelectControl(firstNameField);
			}
			else if (v9 == 1) {
				d2_SelectControl(surnameField);
			}
			redraw = 0;
		}
		if (v9 == 0) {
			if (io_LastKeyScancode == 0x1c) {
				strcpy(d2_PlayerFirstName, PLAYER_CONTROL_STRING(firstNameField));
				v9 = 1;
				redraw = 1;
				io_LastKeyScancode = 0;
			}
		}
		else if (v9 == 1) {
			if (io_LastKeyScancode == 0x1c) {
				strcpy(d2_PlayerFamilyName, PLAYER_CONTROL_STRING(surnameField));
				v9 = 2;
				redraw = 1;
				io_LastKeyScancode = 0;
			}
		}
		else if (v9 == 2) {
			d2_UpdateRadioGroup(list1);
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == s1[0]) {
					d2_PlayerGender = 0;
					v9 = 3;
					redraw = 1;
				}
				else if (d2_CurrentElementId == s1[1]) {
					d2_PlayerGender = 1;
					v9 = 3;
					redraw = 1;
				}
			}
		}
		else if (v9 == 3) {
			d2_UpdateRadioGroup(list2);
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == s2[1]) {
					d2_PlayerFaith = 1;
					v9 = 4;
					redraw = 1;
				}
				else if (d2_CurrentElementId == s2[0]) {
					d2_PlayerFaith = 0;
					v9 = 4;
					redraw = 1;
				}
			}
		}
		else if (v9 == 4) {
			d2_UpdateRadioGroup(list);
			if (io_LastKeyScancode == 0x1c) {
				v9 = 5;
				redraw = 1;
			}
			if (0x59a <= d2_DialogButtonAction && d2_DialogButtonAction < 0x5a2) {
				for (j = 0; j < 8; j++) {
					n = sel[j];
					if (PLAYER_CONTROL_ADDRESS(n) != (char*) tp_d2_HoveredControl) {
						PLAYER_CONTROL_VALUE(n) = 0;
						PLAYER_CONTROL_STATE(n) = 0;
						PLAYER_CONTROL_DIRTY(n) = 1;
					}
				}
				v9++;
			}
		}
		else if (v9 == 5) {
			d2_MenuPlayerSetup[0] = 0;
			g_7e23e1 = 0;
			g_7e23e2 = 0x12;
			n = PLAYER_CONTROL_RESOURCE(
				*(int*) (((list * 8 - list) * 5 + *(int*) (list * 0x8c + PLAYER_RADIO_SELECTED)) * 4 + PLAYER_RADIO_IDS)
			);
			id = *(int*) &d2_MenuPlayerSetup[0];
			if ((char) id == -1) {
				d2_PlayerCoatOfArms = n;
			}
			else {
				d2_PlayerCoatOfArms = n;
				result = 1;
			}
			if ((char) id == -1) {
				result = a1;
			}
			d2_DialogCloseRequested = 1;
		}
		if (main_RunFrameLoop((int (*)(void)) d2_RunChoosePlayerDialog, a0) != 0) {
			continue;
		}
		d2_ClearRadioGroup(list1);
		d2_ClearRadioGroup(list2);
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
