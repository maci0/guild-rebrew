#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_LoadForm(int a, int b, const char *name);
extern void d2_CenterDialogWindows(int obj);
extern void d2_SetForm(int obj, int a);
int io_AppendText(char*, ...);
extern int d2_GetWindowListItem(int obj, int a, int b);
extern int d2_CreateRadioGroup(int a, int b, int c, int d);
extern int main_RunFrameLoop(int proc, int a);
extern void d2_DestroyForm(int obj);
extern void d2_UpdateRadioGroup(int obj);
extern void hst_SetHistoryScrollModeFlag(int a);
extern void d2_SetFormVisibility(int obj, int a);
extern int cut_PlayEventScript(const char *name);
extern void cut_WaitForScript(int a);
extern int gm_FindHeadIconIndex(const char *name);
extern int d2_RunChooseCharacterIntroDialog();
extern int d2_ShowChooseProfessionDialog(int a);
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/character_stat_record.h"
CharacterStatRecord gm_GetStatRecord(int);
#else
extern unsigned int *gm_GetStatRecord(char *buf, unsigned char a);
#endif
#if defined(REBREW_GOLD)
char d3_SelectSceneContext(int, char);
#else
extern void d3_SelectSceneContext(int a, int b);
#endif
extern int d2_OpenMessageBox(int a, int b);
extern int d2_RunParentProfessionSelection(int a);
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_7e242c;
extern int d2_PlayerHeadIcon;

#if defined(REBREW_GOLD)
void d2_CenterTopLevelWindows(int);
void d2_FreeWindowSlot(int);
void hst_SetHistoryScrollMode(unsigned char);
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_CreateRadioGroup ((int (*)(int, ...))0x46c480)
#define main_GetLanguage ((int (*)(void))0x5190d0)
#define hst_SetHistoryScrollModeFlag hst_SetHistoryScrollMode
#define d2_RunChooseMissionDialog ((int (*)(void))0x4b4040)
#define cut_PlayEventScript ((int (*)(const char*))0x4e2bf0)
#define d2_RunChooseCharacterIntroDialog ((int (*)(int))0x536fe0)
#define d2_RunParentProfessionSelection ((int (*)(int))0x535a60)
#define d2_DialogCloseRequested (*(int*)0x6f22a0)
#define d2_DialogButtonAction (*(int*)0xf8a668)
#define d2_CurrentElementId (*(int*)0x5fe710)
#define io_RightButtonReleased (*(int*)0x14673a0)
#define io_LastKeyScancode (*(char*)0x1468410)
#define d2_SuppressOverlay (*(int*)0x6ed9d4)
#define g_7e242c (*(int*)0x75e5ec)
#define d2_PlayerHeadIcon (*(int*)0x75e628)
#define main_LoopFlags (*(int*)0x760638)
#define HISTORY_MODE_ADDRESS 0x6f365c
#define HISTORY_SCROLL_MODE_VALUE (*(unsigned char*)0x6f0724)
#define HISTORY_FLAGS_ADDRESS 0x6f23f8
#define HISTORY_PARENT_DIALOG_ADDRESS 0x624940
#define HISTORY_PARENT_TEXT_ADDRESS 0x1440da4
#define HISTORY_PROFESSION_ADDRESS 0x75e5a3
#define HISTORY_STATS_ADDRESS 0x75e5f0
#define HISTORY_HEAD_NAME_ADDRESS 0x624edc
#define HISTORY_ENTER_SCRIPT 0x62512c
#define HISTORY_LEAVE_SCRIPT 0x625110
#define HISTORY_CALLBACK 0x536be0
#define HISTORY_ACCEPT_ACTION 0
#elif defined(REBREW_GOLDDE) /* German twins GOLDDE 0x524ec0: paired native operands (D18) */
#define HISTORY_MODE_ADDRESS 0x71f81c
#define HISTORY_SCROLL_MODE_VALUE (*(int*)0x71bbf4)
#define HISTORY_FLAGS_ADDRESS 0x71d8d0
#define HISTORY_PARENT_DIALOG_ADDRESS 0x64dbc8
#define HISTORY_PARENT_TEXT_ADDRESS 0x1450e64
#define HISTORY_PROFESSION_ADDRESS 0x78a763
#define HISTORY_STATS_ADDRESS 0x78a7b0
#define HISTORY_HEAD_NAME_ADDRESS 0x64e17c
#define HISTORY_ENTER_SCRIPT 0x64e3cc
#define HISTORY_LEAVE_SCRIPT 0x64e3b0
#define HISTORY_CALLBACK 0x524ec0
#define HISTORY_ACCEPT_ACTION 2
#else
#define HISTORY_MODE_ADDRESS 0x7766fc
#define HISTORY_SCROLL_MODE_VALUE (*(int*)0x7728d4)
#define HISTORY_FLAGS_ADDRESS 0x7747b0
#define HISTORY_PARENT_DIALOG_ADDRESS 0x6a37f8
#define HISTORY_PARENT_TEXT_ADDRESS 0x14abf04
#define HISTORY_PROFESSION_ADDRESS 0x7e23e3
#define HISTORY_STATS_ADDRESS 0x7e2430
#define HISTORY_HEAD_NAME_ADDRESS 0x6a3db4
#define HISTORY_ENTER_SCRIPT 0x6a4040
#define HISTORY_LEAVE_SCRIPT 0x6a4024
#define HISTORY_CALLBACK 0x53dc20
#define HISTORY_ACCEPT_ACTION 2
#endif

#if defined(REBREW_GOLD)
#define ADDR_68116C 0x602504
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x524ec0: addresses read from its body (D18) */
#define ADDR_68116C 0x62b7bc
#else
#define ADDR_68116C 0x68116c
#endif
/* ADDRESS: GOLDTL 0x0053dc20 */
/* ADDRESS: GOLDDE 0x00524ec0 */
int d2_RunChooseHistoryDialog(void)
{
#if defined(REBREW_GOLD)
	CharacterStatRecord statRecord;
#else
	char buf[8];
#endif
	int retry;
	int again;
	int firstOption;
	int lastOption;
	int v12;
	int v13;
	int mode;
	int v2;
	int r;
	int obj;
	int v4;
	int dlg;
#if !defined(REBREW_GOLD)
	unsigned int *p;
#endif

	retry = 0;
	again = 0;
	v12 = -1;
	v13 = 0xff;
	v2 = 0;
	obj = d2_LoadForm(0, 0, (const char *) ADDR_68116C);
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 0);
	if (main_GetLanguage()) {
		v4 = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac4, 0x1ac2, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, v4);
		lastOption = d2_GetWindowListItem(obj, 0, v4 + 1);
		dlg = d2_CreateRadioGroup(3, firstOption, lastOption, d2_GetWindowListItem(obj, 0, v4 + 2));
	} else {
		v4 = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac3, 0x1ac4, 0x1ac2, 0x1ac3,
		    0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, v4);
		v12 = d2_GetWindowListItem(obj, 0, v4 + 1);
		lastOption = d2_GetWindowListItem(obj, 0, v4 + 2);
		dlg = d2_CreateRadioGroup(4, firstOption, v12, lastOption, d2_GetWindowListItem(obj, 0, v4 + 3));
	}
	if (*(int *) HISTORY_MODE_ADDRESS == 0) {
		mode = 2;
	} else if (*(int *) HISTORY_MODE_ADDRESS == 1) {
		mode = 0;
	} else if (*(int *) HISTORY_MODE_ADDRESS == 2) {
		mode = 1;
	} else {
		goto label_53dd68;
	}
	d2_SelectRadioGroup(dlg, mode);
label_53dd68:
	r = main_RunFrameLoop(HISTORY_CALLBACK, 0xc6);
	for (;;) {
		if (!r) {
			d2_ClearRadioGroup(dlg);
			d2_DestroyForm(obj);
			if (again) {
				*(int *) HISTORY_FLAGS_ADDRESS |= 8;
				return again;
			}
			*(int *) HISTORY_FLAGS_ADDRESS = 0;
			return 0;
		}
		d2_UpdateRadioGroup(dlg);
		if (io_RightButtonReleased || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == HISTORY_ACCEPT_ACTION || io_LastKeyScancode == 0x1c || retry) {
			if (v2) {
				goto label_53de5c;
			}
			if (d2_CurrentElementId != firstOption) {
				if (d2_CurrentElementId == v12) {
					mode = 2;
					goto label_53de0b;
				}
				if (d2_CurrentElementId == lastOption || io_LastKeyScancode == 0x1c) {
					mode = 0;
					hst_SetHistoryScrollModeFlag(mode);
				}
			} else {
				mode = 1;
label_53de0b:
				hst_SetHistoryScrollModeFlag(mode);
			}
			*(int *) HISTORY_MODE_ADDRESS = HISTORY_SCROLL_MODE_VALUE;
			if (*(int *) HISTORY_MODE_ADDRESS == 0) {
				mode = 2;
label_53de37:
				d2_SelectRadioGroup(dlg, mode);
			} else if (*(int *) HISTORY_MODE_ADDRESS == 1) {
				mode = 0;
				goto label_53de37;
			} else if (*(int *) HISTORY_MODE_ADDRESS == 2) {
				mode = 1;
				d2_SelectRadioGroup(dlg, mode);
			}
			d2_SetFormVisibility(obj, 0);
			v13 = d2_RunChooseMissionDialog();
			d2_SetFormVisibility(obj, 1);
label_53de5c:
			d2_SetFormVisibility(obj, 0);
			retry = 0;
			if (v13 != 0xff || v2) {
				g_7e242c = v13;
				if (!v2) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript((const char *) HISTORY_ENTER_SCRIPT));
				}
				v2 = 0;
				again = d2_RunChoosePlayerDialog(0xc6, 0);
				if (again == 0) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript((const char *) HISTORY_LEAVE_SCRIPT));
					retry = 1;
				} else {
					v4 = d2_RunChooseCharacterIntroDialog(0);
					if (v4 == 1) {
						d2_SuppressOverlay = v4;
						*(int *) HISTORY_PARENT_DIALOG_ADDRESS = d2_OpenMessageBox(*(int *) HISTORY_PARENT_TEXT_ADDRESS, 0);
						if (d2_RunParentProfessionSelection(0)) {
label_53df85:
							again = 1;
							d2_DialogCloseRequested = 1;
						} else {
							d3_SelectSceneContext(0, 0);
							v2 = 1;
						}
					} else {
						if (v4 == 0) {
							if (d2_ShowChooseProfessionDialog(0xc6)) {
#if defined(REBREW_GOLD)
								statRecord = gm_GetStatRecord(*(unsigned char*) HISTORY_PROFESSION_ADDRESS);
								*(int*) HISTORY_STATS_ADDRESS = *(int*) &statRecord;
								*(char*) (HISTORY_STATS_ADDRESS + 4) = statRecord.w[2];
#else
								p = gm_GetStatRecord(buf, *(unsigned char *) HISTORY_PROFESSION_ADDRESS);
								*(int *) HISTORY_STATS_ADDRESS = *p;
								*(char *) (HISTORY_STATS_ADDRESS + 4) = *(unsigned short *) &p[1];
#endif
								d2_PlayerHeadIcon =
								    gm_FindHeadIconIndex((const char *) HISTORY_HEAD_NAME_ADDRESS) + 0x639;
								goto label_53df85;
							}
							d3_SelectSceneContext(0, 0);
							again = 0;
							retry = 1;
						} else {
							if (v4 == -1) {
								again = 0;
								v2 = 1;
							}
						}
					}
				}
			}
			d2_SetFormVisibility(obj, 1);
		} else {
			if (v2) {
				goto label_53de5c;
			}
			retry = 0;
			if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
		}
		r = main_RunFrameLoop(HISTORY_CALLBACK, 0xc6);
	}
}
