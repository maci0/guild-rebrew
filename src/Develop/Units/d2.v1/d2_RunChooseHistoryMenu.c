extern char str_Menu_CHOOSEHISTORY[19];
extern char str_it_s[8];
extern char str_Startmenu_B_Persoenliches_esc[30];
extern char str_Startmenu_A_Stadtwahl_esc[26];
extern char str_patrizier_MANN2[16];
extern char str_BLACK[6];
extern int d2_PlayerHeadIcon;
extern char d2_MenuPlayerSetup[];
extern char d2_PlayerProfession;
extern char* txt_TextEntries[];
extern int d2_DialogCloseRequested;
extern int d2_HistoryMenuSelection;
extern int d2_HistoryMessageBoxForm;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

int d3_SelectSceneContext();
int d2_CreateRadioGroup();
int d2_AddToRadioGroup();
int d2_ClearRadioGroup();
int d2_SelectRadioGroup();
int d2_UpdateRadioGroup();
int d2_LoadForm();
int d2_SetFormVisibility();
int d2_CenterDialogWindows();
int d2_DestroyForm();
int d2_GetWindowListItem();
int d2_SetForm();
int d2_StartScreenFade();
int d2_ReleaseOverlaySprite();
int cut_PlayEventScript();
int cut_WaitForScript();
typedef struct {
	short w[3];
} Name6_53e020;
typedef struct {
	char b[5];
} Name5_53e020;

int gm_FindHeadIconIndex();
Name6_53e020 gm_GetStatRecord(int);
int io_AppendText(char*, ...);
int d2_OpenMessageBox();
int main_RunFrameLoop();
int d2_RunParentProfessionSelection(void);
int d2_ShowChooseProfessionDialog();
int d2_RunChoosePlayerDialog();
int d2_RunChooseCharacterIntroDialog();

#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLDTL 0x0053e020 */
int d2_RunChooseHistoryMenu(void)
{
	int accepted_selection;
	int multiplayer_mission_control;
	int retry_selection;
	int dialog;
	int list_base_or_final_control_or_fade;
	int default_mission_control;
	int mission_one_control;
	int mission_two_control;
	int group;
	int r;
	Name6_53e020 profession_stats;

	accepted_selection = 0;
	retry_selection = 0;
	multiplayer_mission_control = -1;
	dialog = d2_LoadForm(0, 0, (int) str_Menu_CHOOSEHISTORY);
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	list_base_or_final_control_or_fade = io_AppendText((char*) (0x1ac5), 0x1ac7, 0x1ac8, 0x1ac9, 0x1aca);
	default_mission_control = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade);
	mission_one_control = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade + 1);
	mission_two_control = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade + 2);
	list_base_or_final_control_or_fade = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade + 3);
	if (*&gm_PlayerCount > 1) {
		multiplayer_mission_control = d2_GetWindowListItem(dialog, 0, io_AppendText(str_it_s, 2, 0x1acb));
	}
	if (d2_HistoryMenuSelection <= -1) {
		d2_HistoryMenuSelection = -1;
	}
	group = d2_CreateRadioGroup(
		4,
		default_mission_control,
		mission_one_control,
		mission_two_control,
		list_base_or_final_control_or_fade
	);
	r = d2_HistoryMenuSelection;
	if (r != -1) {
		d2_SelectRadioGroup(group, r + 1);
	}
	else {
		d2_SelectRadioGroup(group, 0);
	}
	d2_AddToRadioGroup(group, d2_GetWindowListItem(dialog, 0, io_AppendText((char*) (0x7e))));
	for (;;) {
		if (main_RunFrameLoop((int) d2_RunChooseHistoryMenu, 0xc6) == 0) {
			break;
		}
		d2_UpdateRadioGroup(group);
		if (io_RightButtonReleased || *(unsigned char*) &io_LastKeyScancode == 1 || *&d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		r = *&d2_DialogButtonAction;
		if (r == 2 || retry_selection) {
			retry_selection = 0;
			if (d2_CurrentElementId == default_mission_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 0xff;
			}
			else if (d2_CurrentElementId == mission_one_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 1;
			}
			else if (d2_CurrentElementId == mission_two_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 2;
			}
			else if (d2_CurrentElementId == list_base_or_final_control_or_fade) {
				*(unsigned char*) &gm_SelectedMissionIndex = 3;
			}
			else if (d2_CurrentElementId == multiplayer_mission_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 5;
			}
			r = *&gm_SelectedMissionIndex;
			d2_HistoryMenuSelection = r;
			if (r != -1) {
				d2_SelectRadioGroup(group, r + 1);
			}
			else {
				d2_SelectRadioGroup(group, 0);
			}
			d2_SetFormVisibility(dialog, 0);
			*&main_LoopFlags = 0x12d6;
			cut_EventLoopFlags = 0x12d6;
			cut_WaitForScript(cut_PlayEventScript((int) str_Startmenu_B_Persoenliches_esc));
			accepted_selection = d2_RunChoosePlayerDialog(0xc6, 0);
			if (accepted_selection == 0) {
				*&main_LoopFlags = 0x12d6;
				cut_EventLoopFlags = 0x12d6;
				cut_WaitForScript(cut_PlayEventScript((int) str_Startmenu_A_Stadtwahl_esc));
			}
			else {
				r = d2_RunChooseCharacterIntroDialog(0);
				if (r == 1) {
					d2_SuppressOverlay = r;
					d2_HistoryMessageBoxForm = d2_OpenMessageBox((int) txt_TextEntries[6905], 0);
					if (d2_RunParentProfessionSelection(0) == 0) {
						d3_SelectSceneContext(0, 0);
						retry_selection = 1;
					}
				}
				else if (r == 0) {
					if (d2_ShowChooseProfessionDialog(0xc6) != 0) {
						profession_stats = gm_GetStatRecord((unsigned char) d2_PlayerProfession);
						*(Name5_53e020*) (d2_MenuPlayerSetup + 0x50) = *(Name5_53e020*) &profession_stats;
						d2_PlayerHeadIcon = gm_FindHeadIconIndex((int) str_patrizier_MANN2) + 0x639;
					}
					else {
						d3_SelectSceneContext(0, 0);
						accepted_selection = 0;
						retry_selection = 1;
					}
				}
				else if (r == -1) {
					accepted_selection = 0;
					retry_selection = 1;
				}
			}
			d2_SetFormVisibility(dialog, 1);
			if (accepted_selection != 0) {
				if (*&gm_PlayerCount >= 1) {
					*(int*) &gm_ClientModeFlags |= 8;
				}
				d2_DialogCloseRequested = 1;
				accepted_selection = 1;
			}
		}
		else {
			retry_selection = 0;
			if (r == 1) {
				d2_DialogCloseRequested = r;
			}
		}
	}
	d2_ClearRadioGroup(group);
	d2_DestroyForm(dialog);
	if (accepted_selection != 0) {
		list_base_or_final_control_or_fade =
			d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 100, 1);
		*&main_LoopFlags = 0x12d6;
		cut_EventLoopFlags = 0x12d6;
		cut_WaitForScript(cut_PlayEventScript(0x6a4060));
		if (list_base_or_final_control_or_fade != 0) {
			d2_ReleaseOverlaySprite(list_base_or_final_control_or_fade);
			return accepted_selection;
		}
	}
	else {
		*&main_LoopFlags = 0x12d6;
		cut_EventLoopFlags = 0x12d6;
		cut_WaitForScript(cut_PlayEventScript((int) str_Startmenu_A_Stadtwahl_esc));
	}
	return accepted_selection;
}
