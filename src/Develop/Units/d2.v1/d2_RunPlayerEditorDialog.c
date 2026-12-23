/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include <windows.h>
#include <string.h>

#include "Develop/Units/d3/d3_object_view_tl.h"
/* clang-format on */
extern char io_GameIniPath[];      /* ini file path */
extern char d2_PlayerFirstName[];  /* first name buffer (0x20) */
extern char d2_PlayerFamilyName[]; /* family name buffer (0x20) */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
struct NT_SESSION_INFO {
	short a;
	short b;
	short record_size;
	char player_name[0x20];
	unsigned char player_count;
	char pad;
	short server_port;
	char rest[0x40];
};
struct NT_PUBLISHED_SESSION_SLOT {
	struct NT_SESSION_INFO info;
	int slot_state;
};
extern struct NT_PUBLISHED_SESSION_SLOT nt_PublishedSessionSlot;
extern int* lb_LobbyPlayerList;       /* entity list head */
extern int* d2_LobbyLocalPlayerEntry; /* rejected entity */
extern char* tp_d2_HoveredControl;    /* element of the current player */
extern int d2_RadioGroupItems[];
extern int g_102cbcc[];
extern char d2_WindowMetricsView[];
extern char d2_MenuPlayerSetup[];
extern int d2_PlayerCoatOfArms;
extern char d2_PlayerGender;
extern char d2_PlayerFaith;
extern char* txt_TextEntries[];
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_CreateButtonRow(int, int, int*, int, ...);
int d2_CreateRadioGroup(int, ...);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
char* d2_GetControlValue(int);
void d2_DestroyForm(int);
void d2_UpdateRadioGroup(int);
int d3_GetSceneEntry(int);
int cm_RequestClearSceneEntries(void);
int lb_GetPlayerList(void);
void cm_StepCommandQueue(void);
int main_RunFrameLoop(int (*)(void), int);
char* itoa(int, char*, int);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/client_types.h"
extern char io_LastKeyScancode;
extern signed char gm_SelectedMissionIndex;
#define d2_PlayerFirstName (d2_MenuPlayerSetup + 0x0a)
#define d2_PlayerFamilyName (d2_MenuPlayerSetup + 0x2a)
#define d2_PlayerCoatOfArms (*(int*) (d2_MenuPlayerSetup + 0x04))
#define d2_PlayerGender (d2_MenuPlayerSetup[0x08])
#define d2_PlayerFaith (d2_MenuPlayerSetup[0x09])
#define D2_RADIO_CONTROL(g)                                                                                            \
	(((D2_RADIO_GROUP*) (d2_RadioGroups + 4))[(g)].ids[((D2_RADIO_GROUP*) (d2_RadioGroups + 4))[(g)].sel])
#define D2_CENTER_DIALOG_WINDOWS d2_CenterDialogWindows
#define D2_SET_SLOT_VISIBILITY d2_SetSlotVisibility
#define D2_DESTROY_FORM d2_DestroyForm
#define D2_WIN_WIDTH_VIEW(id) (d2_Windows[(id)].width)
#define D2_CTL_PTR(idx) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[(idx)])
#define D2_CTL_V008(idx) (((D2_CONTROL_GOLD*) d2_Controls)[(idx)].resource_id)
#define D2_CTL_V038(idx) (((D2_CONTROL_GOLD*) d2_Controls)[(idx)].value_028)
#define D2_CTL_V03C(idx) (((D2_CONTROL_GOLD*) d2_Controls)[(idx)].value_02c)
#define D2_CTL_DISABLED(idx) (((D2_CONTROL_GOLD*) d2_Controls)[(idx)].hidden)
#define D2_CTL_V058(idx) (((D2_CONTROL_GOLD*) d2_Controls)[(idx)].value_048)
#define D2_CTL_V060(idx) (*(int*) &((D2_CONTROL_GOLD*) d2_Controls)[(idx)].unk_050[0])
#define D2_CTL_FLAGS1D0(idx) (((D2_CONTROL_GOLD*) d2_Controls)[(idx)].flags_1c0)
#else
#define D2_RADIO_CONTROL(g) (g_102cbcc[(g) * 35 + d2_RadioGroupItems[(g) * 35]])
#define D2_CENTER_DIALOG_WINDOWS d2_CenterDialogWindows
#define D2_SET_SLOT_VISIBILITY d2_SetSlotVisibility
#define D2_DESTROY_FORM d2_DestroyForm
#define D2_WIN_WIDTH_VIEW(id) (*(int*) ((id) * 0x3cc + (int) d2_WindowMetricsView))
#define D2_CTL_PTR(idx) ((char*) &((D2_CONTROL_TL*) d2_Controls)[(idx)])
#define D2_CTL_V008(idx) (((D2_CONTROL_TL*) d2_Controls)[(idx)].value_008)
#define D2_CTL_V038(idx) (((D2_CONTROL_TL*) d2_Controls)[(idx)].value_038)
#define D2_CTL_V03C(idx) (((D2_CONTROL_TL*) d2_Controls)[(idx)].value_03c)
#define D2_CTL_DISABLED(idx) (((D2_CONTROL_TL*) d2_Controls)[(idx)].disabled)
#define D2_CTL_V058(idx) (((D2_CONTROL_TL*) d2_Controls)[(idx)].value_058)
#define D2_CTL_V060(idx) (((D2_CONTROL_TL*) d2_Controls)[(idx)].value_060)
#define D2_CTL_FLAGS1D0(idx) (((D2_CONTROL_TL*) d2_Controls)[(idx)].flags_1d0)
#endif

/* Player name editor: loads the stored name, religion, sex and crest, lays out
 * the eight crest buttons and runs the modal edit loop until the dialog
 * closes, then writes the selected name back to the ini file. */
/* ADDRESS: GOLDTL 0x005936f0 */
/* ADDRESS: GOLD 0x0058b220 */
/* ADDRESS: GOLDDE 0x0058af50 */
/* ADDRESS: GOLDDETL 0x005793a0 */
int d2_RunPlayerEditorDialog(int msg, int param)
{
	char text[0x100];
	char digit[0x30];
	int out[4];
	int ids[8];
	int first;
	int second;
	int elem6;
	int group;
	int h;
	int w8;
	int w24;
	int cols;
	int sel;
	int result;
	int i;
	int n;
	int p;
	char redraw;
	char* s;
	int sex1;
	int sex0;
	int faith0;
	int faith1;
	int* ent;

	redraw = 1;
	result = 0;
	sel = 0;
	GetPrivateProfileStringA("Network", "Name", "Vorname", d2_PlayerFirstName, 0x20, io_GameIniPath);
	GetPrivateProfileStringA("Network", "Familienname", "Nachname", d2_PlayerFamilyName, 0x20, io_GameIniPath);
	d2_PlayerCoatOfArms = GetPrivateProfileIntA("Network", "Wappen", 0, io_GameIniPath) + 0x59a;
	d2_PlayerGender = GetPrivateProfileIntA("Network", "Geschlecht", 0, io_GameIniPath);
	d2_PlayerFaith = GetPrivateProfileIntA("Network", "Glauben", 0, io_GameIniPath);
	h = d2_LoadForm(0, 0, "Menu\\CHOOSEPLAYER");
	D2_CENTER_DIALOG_WINDOWS(h);
	txt_GetCitySelectInfo(nt_PublishedSessionSlot.info.player_name, text);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1acf), text);
	first = d2_GetWindowListItem(h, 1, io_AppendText((char*) (0x1ad0), 0x1ad2));
	d2_SetForm(h, 2);
	second = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x1ad1), 0x1ad3));
	d2_SetForm(h, 3);
	io_AppendText((char*) (0x1ad4));
	d2_CreateButtonRow(d2_CurrentWindowId, 0x1c, out, 2, (int) txt_TextEntries[6869], (int) txt_TextEntries[6870]);
	sex0 = out[0];
	sex1 = out[1];
	d2_SetForm(h, 4);
	io_AppendText((char*) (0x1ad7));
	d2_CreateButtonRow(d2_CurrentWindowId, 0x1c, out, 2, (int) txt_TextEntries[6872], (int) txt_TextEntries[6873]);
	faith0 = out[0];
	faith1 = out[1];
	d2_SetForm(h, 5);
	io_AppendText((char*) (0x1adb));
	cols = (D2_WIN_WIDTH_VIEW(d2_CurrentWindowId) - 0x20) / 0x30;
	group = d2_CreateRadioGroup(0);
	for (i = 0; i < 8; i++) {
		ids[i] =
			d2_AddElementToWindow((i % cols) * 0x30 + 0x50, (i / cols) * 0x30 + 0x20, i + 0x59a, d2_CurrentWindowId);
		D2_CTL_V058(ids[i]) = 1;
		D2_CTL_V038(ids[i]) = 0;
		D2_CTL_V03C(ids[i]) = 0;
		D2_CTL_V060(ids[i]) = 1;
		D2_CTL_FLAGS1D0(ids[i]) = 3;
		d2_AddToRadioGroup(group, ids[i]);
	}
	d2_SetForm(h, 6);
	elem6 = d2_GetWindowListItem(h, 6, io_AppendText((char*) (0x7e)));
	d2_SetElementValue(first, d2_PlayerFirstName);
	d2_SetElementValue(second, d2_PlayerFamilyName);
	for (i = 0; i < 8; i++) {
		if (D2_CTL_V008(ids[i]) == d2_PlayerCoatOfArms) {
			d2_SelectRadioGroup(group, i);
			break;
		}
	}
	d2_SetBildArgument(first, 0xc);
	d2_SetBildArgument(second, 0xc);
	w8 = d2_CreateRadioGroup(2, sex0, sex1);
	d2_SelectRadioGroup(w8, (*(int*) &d2_PlayerGender) & 0xff);
	w24 = d2_CreateRadioGroup(2, faith0, faith1);
	d2_SelectRadioGroup(w24, d2_PlayerFaith & 0xff);
	d2_ResetSelectionAndInput();
	io_LastKeyScancode = 0;
	for (i = 0; i < 8; i++) {
		D2_CTL_DISABLED(ids[i]) = 0;
	}
	for (p = 1; p < 9; p++) {
		ent = (int*) lb_LobbyPlayerList[p];
		if (ent != 0) {
			n = d3_GetSceneEntry((int) ent);
			if (n != 0) {
				if (*(int*) n != 0 && (int*) n != d2_LobbyLocalPlayerEntry) {
					D2_CTL_DISABLED(ids[*(int*) (n + 0xc)]) = 1;
					if (D2_CTL_V038(ids[*(int*) (n + 0xc)]) != 0) {
						D2_CTL_V038(ids[*(int*) (n + 0xc)]) = 0;
						D2_CTL_V038(ids[d2_LobbyLocalPlayerEntry[3]]) = 1;
					}
				}
			}
		}
	}
	for (;;) {
		if (tp_d3_SceneState[1] != 0) {
			tp_d3_SceneState[1] = 0;
			p = cm_RequestClearSceneEntries();
			while (!cm_GetCommandStatus(p)) {
				cm_StepCommandQueue();
			}
			lb_LobbyPlayerList = (int*) lb_GetPlayerList();
			for (i = 0; i < 8; i++) {
				D2_CTL_DISABLED(ids[i]) = 0;
			}
			for (p = 1; p < 9; p++) {
				ent = (int*) lb_LobbyPlayerList[p];
				if (ent != 0) {
					n = d3_GetSceneEntry((int) ent);
					if (n != 0) {
						if (*(int*) n != 0 && (int*) n != d2_LobbyLocalPlayerEntry) {
							D2_CTL_DISABLED(ids[*(int*) (n + 0xc)]) = 1;
							D2_CTL_V038(ids[*(int*) (n + 0xc)]) = 0;
						}
					}
				}
			}
		}
		if (io_RightButtonReleased != 0 || (d2_DialogButtonAction != -1 && d2_CurrentElementId == elem6) ||
			io_LastKeyScancode == 1) {
			if (sel == 0) {
				d2_DialogCloseRequested = 1;
			}
			else {
				sel = sel - 1;
				redraw = 1;
			}
		}
		if (redraw) {
			for (i = 0; i < 5; i++) {
				int slot = d2_GetWindowListItem(h, 0, i);
				if (i <= sel) {
					D2_SET_SLOT_VISIBILITY(slot, 1);
				}
				else {
					D2_SET_SLOT_VISIBILITY(slot, 0);
				}
			}
			if (sel == 0) {
				d2_SelectControl(first);
			}
			else if (sel == 1) {
				d2_SelectControl(second);
			}
			redraw = 0;
		}
		if (sel == 0) {
			if (io_LastKeyScancode == 0x1c) {
				s = d2_GetControlValue(first);
				strcpy(d2_PlayerFirstName, s);
				sel = 1;
				redraw = 1;
				io_LastKeyScancode = 0;
			}
		}
		else if (sel == 1) {
			if (io_LastKeyScancode == 0x1c) {
				s = d2_GetControlValue(second);
				strcpy(d2_PlayerFamilyName, s);
				sel = 2;
				redraw = 1;
				io_LastKeyScancode = 0;
			}
		}
		else if (sel == 2) {
			d2_UpdateRadioGroup(w8);
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == sex0) {
					d2_PlayerGender = 0;
					sel = 3;
					redraw = 1;
				}
				else if (d2_CurrentElementId == sex1) {
					d2_PlayerGender = 1;
					sel = 3;
					redraw = 1;
				}
			}
		}
		else if (sel == 3) {
			d2_UpdateRadioGroup(w24);
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == faith1) {
					d2_PlayerFaith = 1;
					sel = 4;
					redraw = 1;
				}
				else if (d2_CurrentElementId == faith0) {
					d2_PlayerFaith = 0;
					sel = 4;
					redraw = 1;
				}
			}
		}
		else if (sel == 4) {
			d2_UpdateRadioGroup(group);
			if (io_LastKeyScancode == 0x1c) {
				sel = 5;
				redraw = 1;
			}
			if (d2_DialogButtonAction >= 0x59a && d2_DialogButtonAction < 0x5a2) {
				for (i = 0; i < 8; i++) {
					if (D2_CTL_PTR(ids[i]) != tp_d2_HoveredControl) {
						D2_CTL_V038(ids[i]) = 0;
						D2_CTL_V03C(ids[i]) = 0;
						D2_CTL_V060(ids[i]) = 1;
					}
				}
				sel = sel + 1;
			}
		}
		else if (sel == 5) {
			d2_MenuPlayerSetup[0] = 0;
			d2_MenuPlayerSetup[1] = 0;
			d2_MenuPlayerSetup[2] = 0x12;
			d2_PlayerCoatOfArms = D2_CTL_V008(D2_RADIO_CONTROL(group));
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (gm_SelectedMissionIndex != -1 && param != 0) {
				result = 1;
			}
			else {
				result = 1;
			}
			d2_DialogCloseRequested = 1;
		}
		if (main_RunFrameLoop((int (*)(void)) d2_RunChoosePlayerDialog, msg) == 0) {
			d2_ClearRadioGroup(w8);
			d2_ClearRadioGroup(w24);
			d2_ClearRadioGroup(group);
			D2_DESTROY_FORM(h);
			WritePrivateProfileStringA("Network", "Name", d2_PlayerFirstName, io_GameIniPath);
			WritePrivateProfileStringA("Network", "Familienname", d2_PlayerFamilyName, io_GameIniPath);
			itoa(d2_PlayerCoatOfArms - 0x59a, digit, 10);
			WritePrivateProfileStringA("Network", "Wappen", digit, io_GameIniPath);
			itoa((*(int*) &d2_PlayerGender) & 0xff, digit, 10);
			WritePrivateProfileStringA("Network", "Geschlecht", digit, io_GameIniPath);
			itoa(d2_PlayerFaith & 0xff, digit, 10);
			WritePrivateProfileStringA("Network", "Glauben", digit, io_GameIniPath);
			return result;
		}
	}
}
