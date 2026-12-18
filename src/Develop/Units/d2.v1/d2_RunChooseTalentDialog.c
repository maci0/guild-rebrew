#if defined(REBREW_GOLD)
#include <string.h>

extern char* d2_CurrentWindow;
extern char io_LastKeyScancode;
extern char d2_MenuPlayerSetup[140];
extern int g_75e180[11];
extern int g_75e198[6];

#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

int d2_LoadForm(short x, short y, char* name);
void d2_CenterTopLevelWindows(int k);
int d2_SetForm(int k, int i);
void d2_UpdateWindowSpriteBounds(int index);
int io_AppendText(char* format_selector, ...);
int main_RunFrameLoop(int handler_fn, unsigned int flags);
void d2_DrawSegmentedBar(int x0, int y, int len, int t);
int d2_AddElementToWindow(short x, short y, int image, int window);
int d2_GetWindowListItem(int group, int item, int index);
void d2_SetElementEnabledVisibility(int idx, int flag);
void d2_FreeWindowSlot(int index);

#include "Develop/Units/d2.v1/d2_gui.h"

#define TALENT_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_04c)
#define TALENT_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].flags_1c0)
#define TALENT_CONTROL_DISABLED(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].hidden)
#define TALENT_CONTROL_STATE(id) (*(int*) ((char*) d2_Controls + (id) * sizeof(D2_CONTROL_GOLD) + 0x50))
#define TALENT_WINDOW_WIDTH (*(short*) (d2_CurrentWindow + 8))
/* ADDRESS: GOLD 0x00534680 */
int d2_RunChooseTalentDialog(void)
{
	int v_len;
	int v_id;
	int dlg;
	int v_first;
	int v_ret;
	int id;
	int st[11];
	int ids[14];
	int i;
	int j;
	int k;
	int y;
	int act;

	v_ret = 0;
	memset((void*) g_75e198, 0, 24);
	v_first = 1;
	v_len = 0x7e;
	memcpy(st, (void*) g_75e180, 44);
	v_id = -1;

	for (i = 4; i < 6; i++) {
		if (i < 4) {
			st[6 + st[i]] = st[6 + st[i]] + 21.0f;
		}
		else {
			st[6 + st[i]] = st[6 + st[i]] + 63.0;
		}
	}

	memcpy((void*) g_75e180, st, 44);

	dlg = d2_LoadForm(0, 0, "menu\\choosecharacter_talent");
	d2_CenterTopLevelWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_UpdateWindowSpriteBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) 0x1ae2);

	if (main_RunFrameLoop((int) d2_RunChooseTalentDialog, 0x12d6) != 0) {
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}

			if (v_first != 0) {
				d2_SetForm(dlg, 1);
				io_AppendText("$C$A");

				i = 0;
				y = 0x1c;
				for (; y < 0xd5; i++, y += 0x25) {
					io_AppendText("%s:$N", i + 0x16b7);
					d2_DrawSegmentedBar(0xd2, y, st[6 + i], 0x4d9);

					id = d2_AddElementToWindow(TALENT_WINDOW_WIDTH - 0x2c,
					                           i * 0x25 + 0x1c,
					                           0x519,
					                           d2_CurrentWindowId);
					ids[2 * i] = id;
					TALENT_CONTROL_VALUE(id) = 1;
					TALENT_CONTROL_FLAGS(id) = 3;

					id = d2_AddElementToWindow(TALENT_WINDOW_WIDTH - 0x18,
					                           i * 0x25 + 0x1c,
					                           0x51a,
					                           d2_CurrentWindowId);
					ids[2 * i + 1] = id;
					TALENT_CONTROL_VALUE(id) = 1;
					TALENT_CONTROL_FLAGS(id) = 3;
				}

				io_AppendText((char*) 0x1ae3);
				d2_DrawSegmentedBar(0xd2, 0xec, v_len, 0x4d9);
				v_id = d2_GetWindowListItem(dlg, 1,
				                            io_AppendText((char*) 0x1ae4));

				for (i = 0; i < 5; i++) {
					if (st[6 + i] > g_75e198[i]) {
						id = ids[2 * i];
						TALENT_CONTROL_DISABLED(id) = 0;
						TALENT_CONTROL_STATE(id) = 0;
					}
					else {
						id = ids[2 * i];
						TALENT_CONTROL_DISABLED(id) = 1;
						TALENT_CONTROL_STATE(id) = 1;
					}

					if (v_len > 0 && st[6 + i] < 126.0f) {
						id = ids[2 * i + 1];
						TALENT_CONTROL_DISABLED(id) = 0;
						TALENT_CONTROL_STATE(id) = 0;
					}
					else {
						id = ids[2 * i + 1];
						TALENT_CONTROL_DISABLED(id) = 1;
						TALENT_CONTROL_STATE(id) = 1;
					}
				}

				v_first = 0;
			}

			if (v_len != 0) {
				d2_SetElementEnabledVisibility(v_id, 0);
			}
			else {
				d2_SetElementEnabledVisibility(v_id, 1);
			}

			act = d2_DialogButtonAction;
			if (act != -1) {
				if (act == 0 || io_LastKeyScancode == 0x1c) {
					v_ret = 1;
					for (i = 0; i < 5; i++) {
						d2_MenuPlayerSetup[0x50 + i] = (char) st[6 + i];
					}

					switch (st[4]) {
					case 0:
						d2_MenuPlayerSetup[0] = 0x1c;
						break;
					case 1:
						d2_MenuPlayerSetup[0] = 0x31;
						break;
					case 2:
						d2_MenuPlayerSetup[0] = 4;
						break;
					case 3:
						d2_MenuPlayerSetup[0] = 0x37;
						break;
					case 4:
						d2_MenuPlayerSetup[0] = 0x10;
						break;
					}

					switch (st[5]) {
					case 0:
						d2_MenuPlayerSetup[1] = 0x1c;
						break;
					case 1:
						d2_MenuPlayerSetup[1] = 0x25;
						break;
					case 2:
						d2_MenuPlayerSetup[1] = 4;
						break;
					case 3:
						d2_MenuPlayerSetup[1] = 0;
						break;
					case 4:
						d2_MenuPlayerSetup[1] = 0x49;
						break;
					}

					memcpy((void*) g_75e180, st, 44);
					d2_DialogCloseRequested = 1;
				}
				else if (act == 1) {
					d2_DialogCloseRequested = 1;
					continue;
				}

				if (act == 0x519 || act == 0x51a) {
					j = 0;
					v_first = 1;
					for (; j < 0xc; j++) {
						if (d2_CurrentElementId != ids[j]) {
							continue;
						}

						k = j / 2;
						if (j % 2 != 0) {
							if (v_len > 0) {
								st[6 + k] = st[6 + k] + 21.0f;
								v_len = v_len - 21.0f;
							}
						}
						else if (st[6 + k] > g_75e198[k]) {
							st[6 + k] = st[6 + k] - 21.0f;
							v_len = v_len + 21.0f;
						}
					}
				}
			}
		} while (main_RunFrameLoop((int) d2_RunChooseTalentDialog, 0x12d6) != 0);
	}

	d2_FreeWindowSlot(dlg);
	return v_ret;
}
#else
/* clang-format off */
#include <string.h>
/* clang-format on */

extern char* d2_CurrentWindow;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char io_LastKeyScancode;

extern char s_6a3bd4[];
extern char s_6a3bcc[];
extern char s_6a3bc4[];

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
int d2_GetWindowListItem(int, int, int);
void d2_SetElementEnabled(int, int);
int d2_SetForm(int, int);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
int io_AppendText(char*, ...);
void d2_InitWindowBounds(int);
void d2_DrawSegmentedBar(int, int, int, int);
int main_RunFrameLoop(void*, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#if defined(REBREW_GOLD)
void d2_CenterTopLevelWindows(int);
void d2_FreeWindowSlot(int);
void d2_SetElementEnabledVisibility(int, int);
void d2_UpdateWindowSpriteBounds(int);
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_SetElementEnabled d2_SetElementEnabledVisibility
#define d2_InitWindowBounds d2_UpdateWindowSpriteBounds
extern char str_menu_choosecharacter_talent[];
extern char str_C_A[];
extern char str_s_N[];
#define s_6a3bd4 str_menu_choosecharacter_talent
#define s_6a3bcc str_C_A
#define s_6a3bc4 str_s_N
#define TALENT_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_04c)
#define TALENT_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].flags_1c0)
#define TALENT_CONTROL_DISABLED(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].hidden)
#define TALENT_CONTROL_STATE(id) (*(int*) (d2_Controls + (id) * sizeof(D2_CONTROL_GOLD) + 0x50))
#define TALENT_WINDOW_WIDTH (*(short*) (d2_CurrentWindow + 8))
#define TALENT_ACCEPT_ACTION 0
#else
#define TALENT_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_05c)
#define TALENT_CONTROL_FLAGS(id) (((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0)
#define TALENT_CONTROL_DISABLED(id) (((D2_CONTROL_TL*) d2_Controls)[id].disabled)
#define TALENT_CONTROL_STATE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_060)
#define TALENT_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#define TALENT_ACCEPT_ACTION 2
#endif
extern char d2_MenuPlayerSetup[];
#define ADDR_7E23E0 ((int) d2_MenuPlayerSetup)
#define ADDR_7E2430 ((int) (d2_MenuPlayerSetup + 0x50))

#if defined(REBREW_GOLD)
#define ADDR_7E1FD8 0x75e198
#define ADDR_7E1FC0 0x75e180
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5229b0: addresses read from its body (D18) */
#define ADDR_7E1FD8 0x78a358
#define ADDR_7E1FC0 0x78a340
#else
#define ADDR_7E1FD8 0x7e1fd8
#define ADDR_7E1FC0 0x7e1fc0
#endif
/* ADDRESS: GOLDTL 0x0053b1b0 */
/* ADDRESS: GOLDDETL 0x005229b0 */
int d2_RunChooseTalentDialog(void)
{
	int v_len;
	int v_id;
	int v_first;
	int dlg;
	int v_ret;
	int id;
	int st[11];
	int ids[14];
	int i;
	int j;
	int k;
	int y;
	int act;

	v_ret = 0;
	memset((void*) ADDR_7E1FD8, 0, 24);
	v_first = 1;
	v_len = 0x7e;
	memcpy(st, (void*) ADDR_7E1FC0, 44);
	v_id = -1;
	for (i = 4; i < 6; i++) {
		if (i < 4) {
			st[6 + st[i]] = (st[6 + st[i]] + 21.0f);
		}
		else {
			st[6 + st[i]] = (st[6 + st[i]] + 63.0);
		}
	}
	memcpy((void*) ADDR_7E1FC0, st, 44);
	dlg = d2_LoadForm(0, 0, s_6a3bd4);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x1ae2));
	if (main_RunFrameLoop((void*) d2_RunChooseTalentDialog, 0x12d6) != 0) {
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (v_first != 0) {
				d2_SetForm(dlg, 1);
				io_AppendText((char*) ((int) s_6a3bcc));
				i = 0;
				y = 0x1c;
				for (; i < 5; i++, y += 0x25) {
					io_AppendText((char*) ((int) s_6a3bc4), i + 0x16b7);
					d2_DrawSegmentedBar(0xd2, y, st[6 + i], 0x4d9);
					id = d2_AddElementToWindow(TALENT_WINDOW_WIDTH - 0x2c, y, 0x519, d2_CurrentWindowId);
					ids[2 * i] = id;
					TALENT_CONTROL_VALUE(id) = 1;
					TALENT_CONTROL_FLAGS(id) = 3;
					id = d2_AddElementToWindow(TALENT_WINDOW_WIDTH - 0x18, y, 0x51a, d2_CurrentWindowId);
					ids[2 * i + 1] = id;
					TALENT_CONTROL_VALUE(id) = 1;
					TALENT_CONTROL_FLAGS(id) = 3;
				}
				io_AppendText((char*) (0x1ae3));
				d2_DrawSegmentedBar(0xd2, 0xec, v_len, 0x4d9);
				v_id = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1ae4)));
				for (i = 0; i < 5; i++) {
					if (st[6 + i] > ((int*) ADDR_7E1FD8)[i]) {
						id = ids[2 * i];
						TALENT_CONTROL_DISABLED(id) = 0;
						TALENT_CONTROL_STATE(id) = 0;
					}
					else {
						id = ids[2 * i];
						TALENT_CONTROL_DISABLED(id) = 1;
						TALENT_CONTROL_STATE(id) = 1;
					}
					if (v_len > 0 && st[6 + i] < 126.0f) {
						id = ids[2 * i + 1];
						TALENT_CONTROL_DISABLED(id) = 0;
						TALENT_CONTROL_STATE(id) = 0;
					}
					else {
						id = ids[2 * i + 1];
						TALENT_CONTROL_DISABLED(id) = 1;
						TALENT_CONTROL_STATE(id) = 1;
					}
				}
				v_first = 0;
			}
			if (v_len != 0) {
				d2_SetElementEnabled(v_id, 0);
			}
			else {
				d2_SetElementEnabled(v_id, 1);
			}
			act = d2_DialogButtonAction;
			if (act != -1) {
				if (act == TALENT_ACCEPT_ACTION || io_LastKeyScancode == 0x1c) {
					v_ret = 1;
					for (i = 0; i < 5; i++) {
						((char*) ADDR_7E2430)[i] = st[6 + i];
					}
					switch (st[4]) {
					case 0:
						*(char*) ADDR_7E23E0 = 0x1c;
						break;
					case 1:
						*(char*) ADDR_7E23E0 = 0x31;
						break;
					case 2:
						*(char*) ADDR_7E23E0 = 4;
						break;
					case 3:
						*(char*) ADDR_7E23E0 = 0x37;
						break;
					case 4:
						*(char*) ADDR_7E23E0 = 0x10;
						break;
					}
					switch (st[5]) {
					case 0:
						*(char*) (ADDR_7E23E0 + 1) = 0x1c;
						break;
					case 1:
						*(char*) (ADDR_7E23E0 + 1) = 0x25;
						break;
					case 2:
						*(char*) (ADDR_7E23E0 + 1) = 4;
						break;
					case 3:
						*(char*) (ADDR_7E23E0 + 1) = 0;
						break;
					case 4:
						*(char*) (ADDR_7E23E0 + 1) = 0x49;
						break;
					}
					d2_DialogCloseRequested = 1;
					memcpy((void*) ADDR_7E1FC0, st, 44);
				}
				else if (act == 1) {
					d2_DialogCloseRequested = 1;
					continue;
				}
				if (act == 0x519 || act == 0x51a) {
					v_first = 1;
					for (j = 0; j < 0xc; j++) {
						if (d2_CurrentElementId != ids[j]) {
							continue;
						}
						k = j / 2;
						if (j % 2 != 0) {
							if (v_len > 0) {
								st[6 + k] = (st[6 + k] + 21.0f);
								v_len = (v_len - 21.0f);
							}
						}
						else if (st[6 + k] > ((int*) ADDR_7E1FD8)[k]) {
							st[6 + k] = (st[6 + k] - 21.0f);
							v_len = (v_len + 21.0f);
						}
					}
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunChooseTalentDialog, 0x12d6) != 0);
	}
	d2_DestroyForm(dlg);
	return v_ret;
}
#endif
