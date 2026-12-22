#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_LoadForm(int a, int b, const char* name);
extern void d2_CenterDialogWindows(int obj);
extern void d2_SetForm(int obj, int a);
int io_AppendText(char*, ...);
extern int d2_GetWindowListItem(int obj, int a, int b);
int d2_CreateRadioGroup(int n, ...);
extern int main_RunFrameLoop(int handler_fn, int flags);
extern void d2_DestroyForm(int obj);
extern void d2_UpdateRadioGroup(int obj);
extern void hst_SetHistoryScrollModeFlag(int a);
extern void d2_SetFormVisibility(int obj, int a);
extern int cut_PlayEventScript(const char* name);
extern void cut_WaitForScript(int a);
extern int gm_FindHeadIconIndex(const char* name);
extern int d2_RunChooseCharacterIntroDialog();
extern int d2_ShowChooseProfessionDialog(int a);
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/character_stat_record.h"
CharacterStatRecord gm_GetStatRecord(int);
#else
extern unsigned int* gm_GetStatRecord(char* buf, unsigned char a);
#endif
#if defined(REBREW_GOLD)
char d3_SelectSceneContext(int, char);
#else
extern void d3_SelectSceneContext(int a, int b);
#endif
extern int d2_OpenMessageBox(int a, int b);
extern int d2_RunParentProfessionSelection(void);
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d2_MenuPlayerSetup[];
extern char* txt_TextEntries[];
extern int d2_RunChooseMissionDialogGold(void);
extern int main_GetLanguageId(void);
extern unsigned char hst_HistoryTextActive;
/* Absolute-address store: it may alias d2_DialogButtonAction, so the dialog loop
 * reloads that global as native does instead of caching it in a register.
 * Gold keeps the symbol, where the absolute store lowers the match. */
#if defined(REBREW_GOLDDETL)
#elif !defined(REBREW_GOLD)
#endif

extern int g_7e242c;
extern int d2_PlayerHeadIcon;

#if defined(REBREW_GOLD)
void hst_SetHistoryScrollMode(unsigned char);
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_DestroyForm d2_FreeWindowSlot
#define main_GetLanguage ((int (*)(void)) main_GetLanguageId)
#define hst_SetHistoryScrollModeFlag hst_SetHistoryScrollMode
#define d2_RunChooseMissionDialog ((int (*)(void)) d2_RunChooseMissionDialogGold)
#define cut_PlayEventScript ((int (*)(const char*)) 0x4e2bf0)
#define d2_RunChooseCharacterIntroDialog ((int (*)(int)) d2_RunChooseCharacterIntroDialog)
#define d2_RunParentProfessionSelection ((int (*)(int)) d2_RunParentProfessionSelection)
#define g_7e242c (*(int*) ((char*) d2_MenuPlayerSetup + 0x4c))
#define d2_PlayerHeadIcon (*(int*) ((char*) d2_MenuPlayerSetup + 0x88))
#define HISTORY_SCROLL_MODE_VALUE (hst_HistoryTextActive)
#define HISTORY_PARENT_DIALOG_ADDRESS 0x624940
#define HISTORY_PARENT_TEXT_ADDRESS ((int) txt_TextEntries + 0x6be4)
#define HISTORY_ENTER_SCRIPT "Startmenu/B_Persoenliches.esc"
#define HISTORY_LEAVE_SCRIPT "Startmenu/A_Stadtwahl.esc"
#define HISTORY_ACCEPT_ACTION 0
#elif defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x524ec0: paired native operands (D18) */
extern int d2_HistoryMessageBoxForm;
extern char str_Startmenu_B_Persoenliches_esc[30];
extern char str_Startmenu_A_Stadtwahl_esc[26];
#define HISTORY_SCROLL_MODE_VALUE (*(int*) &hst_HistoryTextActive)
#define HISTORY_PARENT_DIALOG_ADDRESS ((int) &d2_HistoryMessageBoxForm)
#define HISTORY_PARENT_TEXT_ADDRESS ((int) txt_TextEntries + 0x6be4)
#define HISTORY_ENTER_SCRIPT ((int) str_Startmenu_B_Persoenliches_esc)
#define HISTORY_LEAVE_SCRIPT ((int) str_Startmenu_A_Stadtwahl_esc)
#define HISTORY_ACCEPT_ACTION 2
#else
extern int d2_HistoryMessageBoxForm;
extern char str_Startmenu_B_Persoenliches_esc[30];
extern char str_Startmenu_A_Stadtwahl_esc[26];
#define HISTORY_SCROLL_MODE_VALUE (*(int*) &hst_HistoryTextActive)
#define HISTORY_PARENT_DIALOG_ADDRESS ((int) &d2_HistoryMessageBoxForm)
#define HISTORY_PARENT_TEXT_ADDRESS ((int) txt_TextEntries + 0x6be4)
#define HISTORY_ENTER_SCRIPT ((int) str_Startmenu_B_Persoenliches_esc)
#define HISTORY_LEAVE_SCRIPT ((int) str_Startmenu_A_Stadtwahl_esc)
#define HISTORY_ACCEPT_ACTION 2
#endif
extern int d2_HistorySpeedMode;
extern char d2_MenuPlayerSetup[];
extern char str_patrizier_MANN2[16];
extern char str_Menu_CHOOSEHISTORY[19];
#define HISTORY_MODE_ADDRESS ((int) &d2_HistorySpeedMode)
#define HISTORY_FLAGS_ADDRESS ((int) &gm_ClientModeFlags)
#define HISTORY_PROFESSION_ADDRESS ((int) (d2_MenuPlayerSetup + 3))
#define HISTORY_STATS_ADDRESS ((int) (d2_MenuPlayerSetup + 0x50))
#define HISTORY_HEAD_NAME_ADDRESS ((int) str_patrizier_MANN2)
#define HISTORY_CALLBACK ((int) d2_RunChooseHistoryDialog)
#define ADDR_68116C ((int) str_Menu_CHOOSEHISTORY)
extern unsigned char hst_HistoryTextActive;
/* ADDRESS: GOLDTL 0x0053dc20 */
/* ADDRESS: GOLDDETL 0x00524ec0 */
/* ADDRESS: GOLDDE 0x00536980 */
int d2_RunChooseHistoryDialog(void)
{
#if defined(REBREW_GOLD)
	CharacterStatRecord statRecord;
#else
	char buf[8];
#endif
	int obj;
	int dlg;
	int firstOption;
	int lastOption;
	int v12;
	int v13;
	int v4;
	int mode;
	int r;
	int intro;
	int retry;
	int again;
	int v2;
#if !defined(REBREW_GOLD)
	unsigned int* p;
#endif

	retry = 0;
	v2 = 0;
	v12 = -1;
	v13 = 0xff;
	again = 0;
	obj = d2_LoadForm(0, 0, (const char*) ADDR_68116C);
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 0);
	if (main_GetLanguage()) {
		v4 = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac4, 0x1ac2, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, v4);
		lastOption = d2_GetWindowListItem(obj, 0, v4 + 1);
		dlg = d2_CreateRadioGroup(3, firstOption, lastOption, d2_GetWindowListItem(obj, 0, v4 + 2));
	}
	else {
		v4 = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac3, 0x1ac4, 0x1ac2, 0x1ac3, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, v4);
		v12 = d2_GetWindowListItem(obj, 0, v4 + 1);
		lastOption = d2_GetWindowListItem(obj, 0, v4 + 2);
		dlg = d2_CreateRadioGroup(4, firstOption, v12, lastOption, d2_GetWindowListItem(obj, 0, v4 + 3));
	}
	mode = *(int*) HISTORY_MODE_ADDRESS;
	if (mode == 0) {
		d2_SelectRadioGroup(dlg, 2);
	}
	else if (mode == 1) {
		d2_SelectRadioGroup(dlg, 0);
	}
	else if (mode == 2) {
		d2_SelectRadioGroup(dlg, 1);
	}
	r = main_RunFrameLoop(HISTORY_CALLBACK, 0xc6);
	while (r) {
		d2_UpdateRadioGroup(dlg);
		if (io_RightButtonReleased || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == HISTORY_ACCEPT_ACTION || io_LastKeyScancode == 0x1c || v2 || retry) {
			if (!v2) {
				if (d2_CurrentElementId == firstOption) {
					hst_SetHistoryScrollModeFlag(1);
				}
				else if (d2_CurrentElementId == v12) {
					hst_SetHistoryScrollModeFlag(2);
				}
				else if (d2_CurrentElementId == lastOption || io_LastKeyScancode == 0x1c) {
					hst_SetHistoryScrollModeFlag(0);
				}
				mode = (unsigned char) hst_HistoryTextActive;
				*(int*) HISTORY_MODE_ADDRESS = mode;
				if (mode == 0) {
					d2_SelectRadioGroup(dlg, 2);
				}
				else if (mode == 1) {
					d2_SelectRadioGroup(dlg, 0);
				}
				else if (mode == 2) {
					d2_SelectRadioGroup(dlg, 1);
				}
				d2_SetFormVisibility(obj, 0);
				v13 = d2_RunChooseMissionDialog();
				d2_SetFormVisibility(obj, 1);
			}
			d2_SetFormVisibility(obj, 0);
			retry = 0;
			if (v2 || v13 != 0xff) {
				g_7e242c = v13;
				if (!v2) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript((const char*) HISTORY_ENTER_SCRIPT));
				}
				again = d2_RunChoosePlayerDialog(0xc6, 0);
				v2 = 0;
				if (again == 0) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript((const char*) HISTORY_LEAVE_SCRIPT));
					retry = 1;
				}
				else {
					intro = d2_RunChooseCharacterIntroDialog(0);
					if (intro == 1) {
						d2_SuppressOverlay = 1;
						*(int*) HISTORY_PARENT_DIALOG_ADDRESS =
							d2_OpenMessageBox(*(int*) HISTORY_PARENT_TEXT_ADDRESS, 0);
						if (d2_RunParentProfessionSelection(0)) {
						close_after_parent_selection:
							again = 1;
							d2_DialogCloseRequested = 1;
						}
						else {
							v2 = 1;
							d3_SelectSceneContext(0, 0);
						}
					}
					else if (intro == 0) {
						if (d2_ShowChooseProfessionDialog(0xc6)) {
#if defined(REBREW_GOLD)
							statRecord = gm_GetStatRecord(*(unsigned char*) HISTORY_PROFESSION_ADDRESS);
							*(int*) HISTORY_STATS_ADDRESS = *(int*) &statRecord;
							*(char*) (HISTORY_STATS_ADDRESS + 4) = statRecord.w[2];
#else
							r = *(unsigned char*) HISTORY_PROFESSION_ADDRESS;
							p = gm_GetStatRecord(buf, r);
							*(int*) HISTORY_STATS_ADDRESS = *p;
							*(char*) (HISTORY_STATS_ADDRESS + 4) = *(unsigned short*) &p[1];
#endif
							d2_PlayerHeadIcon = gm_FindHeadIconIndex((const char*) HISTORY_HEAD_NAME_ADDRESS) + 0x639;
							goto close_after_parent_selection;
						}
						d3_SelectSceneContext(0, 0);
						again = 0;
						retry = 1;
					}
					else if (intro == -1) {
						again = 0;
						v2 = 1;
					}
				}
			}
			d2_SetFormVisibility(obj, 1);
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		r = main_RunFrameLoop(HISTORY_CALLBACK, 0xc6);
	}
	d2_ClearRadioGroup(dlg);
	d2_DestroyForm(obj);
	r = again;
	if (r) {
		*(int*) HISTORY_FLAGS_ADDRESS |= 8;
		return r;
	}
	*(int*) HISTORY_FLAGS_ADDRESS = 0;
	return 0;
}
#if !defined(REBREW_GOLD)
#undef d2_DialogCloseRequested
#endif
