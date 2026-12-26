#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_LoadForm(int a, int b, const char* name);
extern void d2_CenterDialogWindows(int obj);
extern void d2_SetForm(int obj, int a);
int io_AppendText(char*, ...);
extern int d2_GetWindowListItem(int obj, int a, int b);
extern int d2_CreateRadioGroup(int count, ...);
extern int main_RunFrameLoop(int proc, int a);
extern void d2_DestroyForm(int obj);
extern void d2_UpdateRadioGroup(int obj);
extern void d2_SetFormVisibility(int obj, int a);
extern int cut_PlayEventScript(const char* name);
extern void cut_WaitForScript(int a);
extern int gm_FindHeadIconIndex(const char* name);
extern int d2_RunChooseCharacterIntroDialog();
extern int d2_ShowChooseProfessionDialog(int a);
#include "Develop/DieGildeAddOn/game/character_stat_record.h"
CharacterStatRecord gm_GetStatRecord(int);
#if defined(REBREW_GOLD)
char d3_SelectSceneContext(int, char);
#else
extern void d3_SelectSceneContext(int a, int b);
#endif
extern int d2_OpenMessageBox(int a, int b);
extern int d2_RunParentProfessionSelection(int a);
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_PlayerHeadIcon;

extern int d2_HistorySpeedMode, d2_HistoryMessageBoxForm;
extern unsigned char hst_HistoryTextActive;
extern char d2_MenuPlayerSetup[140];
extern char* txt_TextEntries[];
typedef struct {
	char b[5];
} Stats5;
/* ADDRESS: GOLD 0x00536be0 */
int d2_RunChooseHistoryDialog(void)
{
	CharacterStatRecord statRecord;
	int retry;
	int again;
	int firstOption;
	int lastOption;
	int secondOption;
	int mission;
	int reenter;
	int obj;
	int radio_group;
	int intro;

	again = 0;
	retry = 0;
	secondOption = -1;
	mission = 0xff;
	reenter = 0;
	obj = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 0);
	if (main_GetLanguage()) {
		radio_group = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac4, 0x1ac2, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, radio_group);
		lastOption = d2_GetWindowListItem(obj, 0, radio_group + 1);
		radio_group = d2_GetWindowListItem(obj, 0, radio_group + 2);
		radio_group = d2_CreateRadioGroup(3, firstOption, lastOption, radio_group);
	}
	else {
		radio_group = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac3, 0x1ac4, 0x1ac2, 0x1ac3, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, radio_group);
		secondOption = d2_GetWindowListItem(obj, 0, radio_group + 1);
		lastOption = d2_GetWindowListItem(obj, 0, radio_group + 2);
		radio_group = d2_GetWindowListItem(obj, 0, radio_group + 3);
		radio_group = d2_CreateRadioGroup(4, firstOption, secondOption, lastOption, radio_group);
	}
	intro = d2_HistorySpeedMode;
	if (intro == 0) {
		d2_SelectRadioGroup(radio_group, 2);
	}
	else if (intro == 1) {
		d2_SelectRadioGroup(radio_group, 0);
	}
	else if (intro == 2) {
		d2_SelectRadioGroup(radio_group, 1);
	}
	while (main_RunFrameLoop((int) d2_RunChooseHistoryDialog, 0xc6) != 0) {
		d2_UpdateRadioGroup(radio_group);
		if (io_RightButtonReleased || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 0 || io_LastKeyScancode == 0x1c || retry || reenter) {
			if (!reenter) {
				if (d2_CurrentElementId == firstOption) {
					hst_SetHistoryScrollModeFlag(1);
				}
				else if (d2_CurrentElementId == secondOption) {
					hst_SetHistoryScrollModeFlag(2);
				}
				else if (d2_CurrentElementId == lastOption || io_LastKeyScancode == 0x1c) {
					hst_SetHistoryScrollModeFlag(0);
				}
				d2_HistorySpeedMode = hst_HistoryTextActive;
				if (d2_HistorySpeedMode == 0) {
					d2_SelectRadioGroup(radio_group, 2);
				}
				else if (d2_HistorySpeedMode == 1) {
					d2_SelectRadioGroup(radio_group, 0);
				}
				else if (d2_HistorySpeedMode == 2) {
					d2_SelectRadioGroup(radio_group, 1);
				}
				d2_SetFormVisibility(obj, 0);
				mission = d2_RunChooseMissionDialogGold();
				d2_SetFormVisibility(obj, 1);
			}
			d2_SetFormVisibility(obj, 0);
			retry = 0;
			if (mission != 0xff || reenter) {
				*(int*) (d2_MenuPlayerSetup + 0x4c) = mission;
				if (!reenter) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript("Startmenu/B_Persoenliches.esc"));
				}
				reenter = 0;
				again = d2_RunChoosePlayerDialog(0xc6, 0);
				if (again == 0) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
					retry = 1;
					goto label_setvis;
				}
				intro = d2_RunChooseCharacterIntroDialog(0);
				if (intro == 1) {
					d2_SuppressOverlay = intro;
					d2_HistoryMessageBoxForm = d2_OpenMessageBox(*(int*) ((char*) txt_TextEntries + 0x6be4), 0);
					if (d2_RunParentProfessionSelection(0) == 0) {
						d3_SelectSceneContext(0, 0);
						goto label_53dfae;
					}
					else {
						again = 1;
						d2_DialogCloseRequested = 1;
					}
				}
				else if (intro == 0) {
					if (d2_ShowChooseProfessionDialog(0xc6)) {
						statRecord = gm_GetStatRecord((unsigned char) d2_MenuPlayerSetup[3]);
						*(Stats5*) (d2_MenuPlayerSetup + 0x50) = *(Stats5*) &statRecord;
						d2_PlayerHeadIcon = gm_FindHeadIconIndex("patrizier_MANN2") + 0x639;
					label_53df85:
						again = 1;
						d2_DialogCloseRequested = again;
						goto label_setvis;
					}
					d3_SelectSceneContext(0, 0);
					again = 0;
					retry = 1;
					goto label_setvis;
				}
				else if (intro == -1) {
					again = 0;
				label_53dfae:
					reenter = 1;
				}
			}
		label_setvis:
			d2_SetFormVisibility(obj, 1);
		}
		else {
			if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = d2_DialogButtonAction;
			}
		}
	}
	d2_ClearRadioGroup(radio_group);
	d2_DestroyForm(obj);
	if (again) {
		*(int*) &gm_ClientModeFlags |= 8;
	}
	else {
		*(float*) &gm_ClientModeFlags = 0.0f;
	}
	return again;
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_LoadForm(int a, int b, const char* name);
extern void d2_CenterDialogWindows(int obj);
extern void d2_SetForm(int obj, int a);
int io_AppendText(char*, ...);
extern int d2_GetWindowListItem(int obj, int a, int b);
extern int d2_CreateRadioGroup(int count, ...);
extern int main_RunFrameLoop(int proc, int a);
extern void d2_DestroyForm(int obj);
extern void d2_UpdateRadioGroup(int obj);
extern void d2_SetFormVisibility(int obj, int a);
extern int cut_PlayEventScript(const char* name);
extern void cut_WaitForScript(int a);
extern int gm_FindHeadIconIndex(const char* name);
extern int d2_RunChooseCharacterIntroDialog();
extern int d2_ShowChooseProfessionDialog(int a);
#include "Develop/DieGildeAddOn/game/character_stat_record.h"
CharacterStatRecord gm_GetStatRecord(int);
#if defined(REBREW_GOLD)
char d3_SelectSceneContext(int, char);
#else
extern void d3_SelectSceneContext(int a, int b);
#endif
extern int d2_OpenMessageBox(int a, int b);
extern int d2_RunParentProfessionSelection(int a);
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_PlayerHeadIcon;

extern int d2_HistorySpeedMode, d2_HistoryMessageBoxForm;
extern unsigned char hst_HistoryTextActive;
extern char d2_MenuPlayerSetup[140];
extern char* txt_TextEntries[];
typedef struct {
	char b[5];
} Stats5;
/* ADDRESS: GOLDTL 0x0053dc20 */
/* ADDRESS: GOLDDETL 0x00524ec0 */
/* ADDRESS: GOLDDE 0x00536980 */
int d2_RunChooseHistoryDialog(void)
{
	CharacterStatRecord statRecord;
	int retry;
	int again;
	int firstOption;
	int lastOption;
	int secondOption;
	int mission;
	int reenter;
	int obj;
	int radio_group;
	int intro;

	again = 0;
	retry = 0;
	secondOption = -1;
	mission = 0xff;
	reenter = 0;
	obj = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 0);
	if (main_GetLanguage()) {
		radio_group = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac4, 0x1ac2, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, radio_group);
		lastOption = d2_GetWindowListItem(obj, 0, radio_group + 1);
		radio_group = d2_GetWindowListItem(obj, 0, radio_group + 2);
		radio_group = d2_CreateRadioGroup(3, firstOption, lastOption, radio_group);
	}
	else {
		radio_group = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac3, 0x1ac4, 0x1ac2, 0x1ac3, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, radio_group);
		secondOption = d2_GetWindowListItem(obj, 0, radio_group + 1);
		lastOption = d2_GetWindowListItem(obj, 0, radio_group + 2);
		radio_group = d2_GetWindowListItem(obj, 0, radio_group + 3);
		radio_group = d2_CreateRadioGroup(4, firstOption, secondOption, lastOption, radio_group);
	}
	intro = d2_HistorySpeedMode;
	if (intro == 0) {
		d2_SelectRadioGroup(radio_group, 2);
	}
	else if (intro == 1) {
		d2_SelectRadioGroup(radio_group, 0);
	}
	else if (intro == 2) {
		d2_SelectRadioGroup(radio_group, 1);
	}
	while (main_RunFrameLoop((int) d2_RunChooseHistoryDialog, 0xc6) != 0) {
		d2_UpdateRadioGroup(radio_group);
		if (io_RightButtonReleased || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2 || io_LastKeyScancode == 0x1c || retry || reenter) {
			if (!reenter) {
				if (d2_CurrentElementId == firstOption) {
					hst_SetHistoryScrollModeFlag(1);
				}
				else if (d2_CurrentElementId == secondOption) {
					hst_SetHistoryScrollModeFlag(2);
				}
				else if (d2_CurrentElementId == lastOption || io_LastKeyScancode == 0x1c) {
					hst_SetHistoryScrollModeFlag(0);
				}
				d2_HistorySpeedMode = hst_HistoryTextActive;
				if (d2_HistorySpeedMode == 0) {
					d2_SelectRadioGroup(radio_group, 2);
				}
				else if (d2_HistorySpeedMode == 1) {
					d2_SelectRadioGroup(radio_group, 0);
				}
				else if (d2_HistorySpeedMode == 2) {
					d2_SelectRadioGroup(radio_group, 1);
				}
				d2_SetFormVisibility(obj, 0);
				mission = d2_RunChooseMissionDialog();
				d2_SetFormVisibility(obj, 1);
			}
			d2_SetFormVisibility(obj, 0);
			retry = 0;
			if (mission != 0xff || reenter) {
				*(int*) (d2_MenuPlayerSetup + 0x4c) = mission;
				if (!reenter) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript("Startmenu/B_Persoenliches.esc"));
				}
				reenter = 0;
				again = d2_RunChoosePlayerDialog(0xc6, 0);
				if (again == 0) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
					retry = 1;
					goto label_setvis;
				}
				intro = d2_RunChooseCharacterIntroDialog(0);
				if (intro == 1) {
					d2_SuppressOverlay = intro;
					d2_HistoryMessageBoxForm = d2_OpenMessageBox(*(int*) ((char*) txt_TextEntries + 0x6be4), 0);
					if (d2_RunParentProfessionSelection(0) == 0) {
						d3_SelectSceneContext(0, 0);
						goto label_53dfae;
					}
					else {
						again = 1;
						d2_DialogCloseRequested = 1;
					}
				}
				else if (intro == 0) {
					if (d2_ShowChooseProfessionDialog(0xc6)) {
						statRecord = gm_GetStatRecord((unsigned char) d2_MenuPlayerSetup[3]);
						*(Stats5*) (d2_MenuPlayerSetup + 0x50) = *(Stats5*) &statRecord;
						d2_PlayerHeadIcon = gm_FindHeadIconIndex("patrizier_MANN2") + 0x639;
					label_53df85:
						again = 1;
						d2_DialogCloseRequested = again;
						goto label_setvis;
					}
					d3_SelectSceneContext(0, 0);
					again = 0;
					retry = 1;
					goto label_setvis;
				}
				else if (intro == -1) {
					again = 0;
				label_53dfae:
					reenter = 1;
				}
			}
		label_setvis:
			d2_SetFormVisibility(obj, 1);
		}
		else {
			if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = d2_DialogButtonAction;
			}
		}
	}
	d2_ClearRadioGroup(radio_group);
	d2_DestroyForm(obj);
	if (again) {
		*(int*) &gm_ClientModeFlags |= 8;
	}
	else {
		*(int*) &gm_ClientModeFlags = 0;
	}
	return again;
}
#endif
