extern char str_Menu_CHOOSEHISTORY[19];
extern char str_it_s[8];
extern char str_Startmenu_B_Persoenliches_esc[30];
extern char str_Startmenu_A_Stadtwahl_esc[26];
extern char str_patrizier_MANN2[16];
extern char str_BLACK[6];
extern int g_7e2468;
extern char g_7e2430[5];
extern char g_7e23e3;
extern int g_14abee0[];
extern int d2_DialogCloseRequested;
extern int d2_ViewportWidth;
extern int d2_ScreenHeight;
int __cdecl d3_SelectSceneContext();
int __cdecl d2_CreateRadioGroup();
int __cdecl d2_AddToRadioGroup();
int __cdecl d2_ClearRadioGroup();
int __cdecl d2_SelectRadioGroup();
int __cdecl d2_UpdateRadioGroup();
int __cdecl d2_LoadForm();
int __cdecl d2_SetFormVisibility();
int __cdecl d2_CenterDialogWindows();
int __cdecl d2_DestroyForm();
int __cdecl d2_GetWindowListItem();
int __cdecl d2_SetForm();
int __cdecl d2_StartScreenFade();
int __cdecl d2_ReleaseOverlaySprite();
int __cdecl cut_PlayEventScript();
int __cdecl cut_WaitForScript();
typedef struct {
	short w[3];
} Name6_53e020;
typedef struct {
	char b[5];
} Name5_53e020;

int __cdecl gm_FindHeadIconIndex();
Name6_53e020 __cdecl gm_GetStatRecord(int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_OpenMessageBox();
int __cdecl main_RunFrameLoop();
int __cdecl d2_RunParentProfessionSelection();
int __cdecl d2_ShowChooseProfessionDialog();
int __cdecl d2_RunChoosePlayerDialog();
int __cdecl d2_RunChooseCharacterIntroDialog();


#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLDTL 0x0053e020 */
int __cdecl d2_RunChooseHistoryMenu(void)
{
	int v12;
	int v13;
	int v1;
	int dialog;
	int v3;
	int v4;
	int v5;
	int v6;
	int group;
	int r;
	Name6_53e020 v11;

	v12 = 0;
	v1 = 0;
	v13 = -1;
	dialog = d2_LoadForm(0, 0, (int) str_Menu_CHOOSEHISTORY);
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	v3 = io_AppendText((char*) (0x1ac5), 0x1ac7, 0x1ac8, 0x1ac9, 0x1aca);
	v4 = d2_GetWindowListItem(dialog, 0, v3);
	v5 = d2_GetWindowListItem(dialog, 0, v3 + 1);
	v6 = d2_GetWindowListItem(dialog, 0, v3 + 2);
	v3 = d2_GetWindowListItem(dialog, 0, v3 + 3);
	if (*&gm_PlayerCount > 1) {
		v13 = d2_GetWindowListItem(dialog, 0, io_AppendText(str_it_s, 2, 0x1acb));
	}
	if (*(int*) 0x776700 <= -1) {
		*(int*) 0x776700 = -1;
	}
	group = d2_CreateRadioGroup(4, v4, v5, v6, v3);
	r = *(int*) 0x776700;
	if (r != -1) {
		d2_SelectRadioGroup(group, r + 1);
	} else {
		d2_SelectRadioGroup(group, 0);
	}
	d2_AddToRadioGroup(group, d2_GetWindowListItem(dialog, 0, io_AppendText((char*) (0x7e))));
	for (;;) {
		if (main_RunFrameLoop((int)d2_RunChooseHistoryMenu, 0xc6) == 0) {
			break;
		}
		d2_UpdateRadioGroup(group);
		if (io_RightButtonReleased || *(unsigned char*) &io_LastKeyScancode == 1 || *&d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		r = *&d2_DialogButtonAction;
		if (r == 2 || v1) {
			v1 = 0;
			if (d2_CurrentElementId == v4) {
				*(unsigned char*) &gm_SelectedMissionIndex = 0xff;
			} else if (d2_CurrentElementId == v5) {
				*(unsigned char*) &gm_SelectedMissionIndex = 1;
			} else if (d2_CurrentElementId == v6) {
				*(unsigned char*) &gm_SelectedMissionIndex = 2;
			} else if (d2_CurrentElementId == v3) {
				*(unsigned char*) &gm_SelectedMissionIndex = 3;
			} else if (d2_CurrentElementId == v13) {
				*(unsigned char*) &gm_SelectedMissionIndex = 5;
			}
			r = *&gm_SelectedMissionIndex;
			*(int*) 0x776700 = r;
			if (r != -1) {
				d2_SelectRadioGroup(group, r + 1);
			} else {
				d2_SelectRadioGroup(group, 0);
			}
			d2_SetFormVisibility(dialog, 0);
			*&main_LoopFlags = 0x12d6;
			cut_EventLoopFlags = 0x12d6;
			cut_WaitForScript(cut_PlayEventScript((int) str_Startmenu_B_Persoenliches_esc));
			v12 = d2_RunChoosePlayerDialog(0xc6, 0);
			if (v12 == 0) {
				*&main_LoopFlags = 0x12d6;
				cut_EventLoopFlags = 0x12d6;
				cut_WaitForScript(cut_PlayEventScript((int) str_Startmenu_A_Stadtwahl_esc));
			} else {
				r = d2_RunChooseCharacterIntroDialog(0);
				if (r == 1) {
					d2_SuppressOverlay = r;
					*(int*) 0x6a37f8 = d2_OpenMessageBox(g_14abee0[9], 0);
					if (d2_RunParentProfessionSelection(0) == 0) {
						d3_SelectSceneContext(0, 0);
						v1 = 1;
					}
				} else if (r == 0) {
					if (d2_ShowChooseProfessionDialog(0xc6) != 0) {
						v11 = gm_GetStatRecord((unsigned char) g_7e23e3);
						*(Name5_53e020*) g_7e2430 = *(Name5_53e020*) &v11;
						g_7e2468 = gm_FindHeadIconIndex((int) str_patrizier_MANN2) + 0x639;
					} else {
						d3_SelectSceneContext(0, 0);
						v12 = 0;
						v1 = 1;
					}
				} else if (r == -1) {
					v12 = 0;
					v1 = 1;
				}
			}
			d2_SetFormVisibility(dialog, 1);
			if (v12 != 0) {
				if (*&gm_PlayerCount >= 1) {
					*(int*) &gm_ClientModeFlags |= 8;
				}
				d2_DialogCloseRequested = 1;
				v12 = 1;
			}
		} else {
			v1 = 0;
			if (r == 1) {
				d2_DialogCloseRequested = r;
			}
		}
	}
	d2_ClearRadioGroup(group);
	d2_DestroyForm(dialog);
	if (v12 != 0) {
		v3 = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 100, 1);
		*&main_LoopFlags = 0x12d6;
		cut_EventLoopFlags = 0x12d6;
		cut_WaitForScript(cut_PlayEventScript(0x6a4060));
		if (v3 != 0) {
			d2_ReleaseOverlaySprite(v3);
			return v12;
		}
	} else {
		*&main_LoopFlags = 0x12d6;
		cut_EventLoopFlags = 0x12d6;
		cut_WaitForScript(cut_PlayEventScript((int) str_Startmenu_A_Stadtwahl_esc));
	}
	return v12;
}
