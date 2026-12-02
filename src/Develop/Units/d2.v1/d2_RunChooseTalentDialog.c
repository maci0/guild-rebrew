#include <string.h>

extern int d2_CurrentWindowId;
extern char* d2_CurrentWindow;
extern char* d2_Controls;
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char io_LastKeyScancode;

extern char s_6a3bd4[];
extern char s_6a3bcc[];
extern char s_6a3bc4[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_DestroyForm(int);
int __cdecl d2_GetWindowListItem(int, int, int);
void __cdecl d2_SetElementEnabled(int, int);
int __cdecl d2_SetForm(int, int);
int __cdecl d2_AddElementToWindow(int, int, int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_InitWindowBounds(int);
void __cdecl d2_DrawSegmentedBar(int, int, int, int);
int __cdecl main_RunFrameLoop(void*, int);
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5229b0: addresses read from its body (D18) */
#define ADDR_7E1FD8 0x78a358
#define ADDR_7E1FC0 0x78a340
#else
#define ADDR_7E1FD8 0x7e1fd8
#define ADDR_7E1FC0 0x7e1fc0
#endif
/* ADDRESS: GOLDTL 0x0053b1b0 */
/* ADDRESS: GOLDDE 0x005229b0 */
int __cdecl d2_RunChooseTalentDialog(void)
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

	v_ret = 0;
	memset((void*) ADDR_7E1FD8, 0, 24);
	v_first = 1;
	v_len = 0x7e;
	memcpy(st, (void*) ADDR_7E1FC0, 44);
	v_id = -1;
	for (i = 4; i < 6; i++) {
		if (i < 4)
			st[6 + st[i]] = (int) (st[6 + st[i]] + 21.0f);
		else
			st[6 + st[i]] = (int) (st[6 + st[i]] + 63.0);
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
			if (io_RightButtonReleased != 0)
				d2_DialogCloseRequested = 1;
			if (v_first != 0) {
				d2_SetForm(dlg, 1);
				io_AppendText((char*) ((int) s_6a3bcc));
				i = 0;
				y = 0x1c;
				for (; i < 5; i++, y += 0x25) {
					io_AppendText((char*) ((int) s_6a3bc4), i + 0x16b7);
					d2_DrawSegmentedBar(0xd2, y, st[6 + i], 0x4d9);
					id = d2_AddElementToWindow(*(int*) (d2_CurrentWindow + 0xc) - 0x2c, y, 0x519, d2_CurrentWindowId);
					ids[2 * i] = id;
					((D2_CONTROL_TL*) (d2_Controls))[id].value_05c = 1;
					((D2_CONTROL_TL*) (d2_Controls))[id].flags_1d0 = 3;
					id = d2_AddElementToWindow(*(int*) (d2_CurrentWindow + 0xc) - 0x18, y, 0x51a, d2_CurrentWindowId);
					ids[2 * i + 1] = id;
					((D2_CONTROL_TL*) (d2_Controls))[id].value_05c = 1;
					((D2_CONTROL_TL*) (d2_Controls))[id].flags_1d0 = 3;
				}
				io_AppendText((char*) (0x1ae3));
				d2_DrawSegmentedBar(0xd2, 0xec, v_len, 0x4d9);
				v_id = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1ae4)));
				for (i = 0; i < 5; i++) {
					if (st[6 + i] > ((int*)ADDR_7E1FD8)[i]) {
						id = ids[2 * i];
						((D2_CONTROL_TL*) (d2_Controls))[id].disabled = 0;
						((D2_CONTROL_TL*) (d2_Controls))[id].value_060 = 0;
					} else {
						id = ids[2 * i];
						((D2_CONTROL_TL*) (d2_Controls))[id].disabled = 1;
						((D2_CONTROL_TL*) (d2_Controls))[id].value_060 = 1;
					}
					if (v_len > 0 && st[6 + i] < 126.0f) {
						id = ids[2 * i + 1];
						((D2_CONTROL_TL*) (d2_Controls))[id].disabled = 0;
						((D2_CONTROL_TL*) (d2_Controls))[id].value_060 = 0;
					} else {
						id = ids[2 * i + 1];
						((D2_CONTROL_TL*) (d2_Controls))[id].disabled = 1;
						((D2_CONTROL_TL*) (d2_Controls))[id].value_060 = 1;
					}
				}
				v_first = 0;
			}
			if (v_len != 0)
				d2_SetElementEnabled(v_id, 0);
			else
				d2_SetElementEnabled(v_id, 1);
			if (d2_DialogButtonAction != -1) {
				if (d2_DialogButtonAction == 2 || io_LastKeyScancode == 0x1c) {
					v_ret = 1;
					for (i = 0; i < 5; i++)
						((char*) 0x7e2430)[i] = (char) st[6 + i];
					switch (st[4]) {
					case 0:
						*(char*) 0x7e23e0 = 0x1c;
						break;
					case 1:
						*(char*) 0x7e23e0 = 0x31;
						break;
					case 2:
						*(char*) 0x7e23e0 = 4;
						break;
					case 3:
						*(char*) 0x7e23e0 = 0x37;
						break;
					case 4:
						*(char*) 0x7e23e0 = 0x10;
						break;
					}
					switch (st[5]) {
					case 0:
						*(char*) 0x7e23e1 = 0x1c;
						break;
					case 1:
						*(char*) 0x7e23e1 = 0x25;
						break;
					case 2:
						*(char*) 0x7e23e1 = 4;
						break;
					case 3:
						*(char*) 0x7e23e1 = 0;
						break;
					case 4:
						*(char*) 0x7e23e1 = 0x49;
						break;
					}
					memcpy((void*) ADDR_7E1FC0, st, 44);
					d2_DialogCloseRequested = 1;
				} else if (d2_DialogButtonAction == 1) {
					d2_DialogCloseRequested = 1;
					continue;
				}
				if (d2_DialogButtonAction == 0x519 || d2_DialogButtonAction == 0x51a) {
					v_first = 1;
					for (j = 0; j < 0xc; j++) {
						if (d2_CurrentElementId != ids[j])
							continue;
						k = j / 2;
						if (j % 2 != 0) {
							if (v_len > 0) {
								st[6 + k] = (int) (st[6 + k] + 21.0f);
								v_len = (int) (v_len - 21.0f);
							}
						} else if (st[6 + k] > ((int*) ADDR_7E1FD8)[k]) {
							st[6 + k] = (int) (st[6 + k] - 21.0f);
							v_len = (int) (v_len + 21.0f);
						}
					}
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunChooseTalentDialog, 0x12d6) != 0);
	}
	d2_DestroyForm(dlg);
	return v_ret;
}
