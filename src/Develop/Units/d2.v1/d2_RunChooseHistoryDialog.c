extern int __cdecl d2_LoadForm(int a, int b, const char *name);
extern void __cdecl d2_CenterDialogWindows(int obj);
extern void __cdecl d2_SetForm(int obj, int a);
extern int __cdecl main_GetLanguage(void);
int __cdecl io_AppendText(char*, ...);
extern int __cdecl d2_GetWindowListItem(int obj, int a, int b);
extern int __cdecl d2_CreateRadioGroup(int a, int b, int c, int d);
extern void __cdecl d2_SelectRadioGroup(int obj, int a);
extern int __cdecl main_RunFrameLoop(int proc, int a);
extern void __cdecl d2_ClearRadioGroup(int obj);
extern void __cdecl d2_DestroyForm(int obj);
extern void __cdecl d2_UpdateRadioGroup(int obj);
extern void __cdecl hst_SetHistoryScrollModeFlag(int a);
extern void __cdecl d2_SetFormVisibility(int obj, int a);
extern int __cdecl d2_RunChooseMissionDialog(void);
extern int __cdecl cut_PlayEventScript(const char *name);
extern void __cdecl cut_WaitForScript(int a);
extern int __cdecl gm_FindHeadIconIndex(const char *name);
extern int __cdecl d2_RunChoosePlayerDialog(int a, int b);
extern int __cdecl d2_RunChooseCharacterIntroDialog(int a);
extern int __cdecl d2_ShowChooseProfessionDialog(int a);
extern unsigned int *__cdecl gm_GetStatRecord(char *buf, unsigned char a);
extern void __cdecl d3_SelectSceneContext(int a, int b);
extern int __cdecl d2_OpenMessageBox(int a, int b);
extern int __cdecl d2_RunParentProfessionSelection(int a);
extern char io_LastKeyScancode;
extern int d2_DialogButtonAction;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_DialogCloseRequested;
extern int g_7e242c;
extern int g_7e2468;
extern int main_LoopFlags;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x524ec0: addresses read from its body (D18) */
#define ADDR_68116C 0x62b7bc
#else
#define ADDR_68116C 0x68116c
#endif
/* ADDRESS: GOLDTL 0x0053dc20 */
/* ADDRESS: GOLDDE 0x00524ec0 */
int __cdecl d2_RunChooseHistoryDialog(void)
{
	char buf[8];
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
	unsigned int *p;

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
	if (*(int *) 0x7766fc == 0) {
		mode = 2;
	} else if (*(int *) 0x7766fc == 1) {
		mode = 0;
	} else if (*(int *) 0x7766fc == 2) {
		mode = 1;
	} else {
		goto label_53dd68;
	}
	d2_SelectRadioGroup(dlg, mode);
label_53dd68:
	r = main_RunFrameLoop((int) d2_RunChooseHistoryDialog, 0xc6);
	for (;;) {
		if (!r) {
			d2_ClearRadioGroup(dlg);
			d2_DestroyForm(obj);
			if (again) {
				*(int *) 0x7747b0 |= 8;
				return again;
			}
			*(int *) 0x7747b0 = 0;
			return 0;
		}
		d2_UpdateRadioGroup(dlg);
		if (io_RightButtonReleased || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2 || io_LastKeyScancode == 0x1c || retry) {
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
			*(int *) 0x7766fc = *(int *) 0x7728d4;
			if (*(int *) 0x7766fc == 0) {
				mode = 2;
label_53de37:
				d2_SelectRadioGroup(dlg, mode);
			} else if (*(int *) 0x7766fc == 1) {
				mode = 0;
				goto label_53de37;
			} else if (*(int *) 0x7766fc == 2) {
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
					cut_WaitForScript(cut_PlayEventScript((const char *) 0x6a4040));
				}
				v2 = 0;
				again = d2_RunChoosePlayerDialog(0xc6, 0);
				if (again == 0) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript((const char *) 0x6a4024));
					retry = 1;
				} else {
					v4 = d2_RunChooseCharacterIntroDialog(0);
					if (v4 == 1) {
						d2_SuppressOverlay = v4;
						*(int *) 0x6a37f8 = d2_OpenMessageBox(*(int *) 0x14abf04, 0);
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
								p = gm_GetStatRecord(buf, *(unsigned char *) 0x7e23e3);
								*(int *) 0x7e2430 = *p;
								*(char *) 0x7e2434 = (char) *(unsigned short *) &p[1];
								g_7e2468 =
								    gm_FindHeadIconIndex((const char *) 0x6a3db4) + 0x639;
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
		r = main_RunFrameLoop((int) d2_RunChooseHistoryDialog, 0xc6);
	}
}
