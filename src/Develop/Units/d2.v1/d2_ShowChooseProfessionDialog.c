

#include <string.h>

// SIZE 0x2f4
struct gadget {
	char pad0[0x5c];
	int visible;
	char pad60[0x6c];
	char label[0x100];
	int font;
	int mode;
	char pad1d4[0x120];
};

#include "Develop/Units/d2.v1/d2_gui.h"
extern char* g_14a5ad8[];
extern int d2_CurrentWindowId;
extern char g_6a3f8c[];
extern int d2_DialogButtonAction;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char g_7e23e3;
#include "Develop/Units/d2.v1/client_dialog_state.h"

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_CreateRadioGroup(int);
int __cdecl d2_AddElementToWindow(int, int, int, int);
void __cdecl d2_AddToRadioGroup(int, int);
int __cdecl main_RunFrameLoop(int (__cdecl*)(int), int);
void __cdecl d2_UpdateRadioGroup(int);
unsigned char __cdecl gm_GetRangeStatId(int, int);
void __cdecl d2_ClearRadioGroup(int);
void __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x00524540 */
int __cdecl d2_ShowChooseProfessionDialog(int flags)
{
	int list;
	int result;
	int h;
	int types[11];
	int ids[11];
	int i;
	int t;
	int id;

	result = 0;
	types[0] = 1;
	types[1] = 2;
	types[2] = 3;
	types[3] = 4;
	types[4] = 5;
	types[5] = 6;
	types[6] = 7;
	types[7] = 0xb;
	types[8] = 0xd;
	types[9] = 0xe;
	types[10] = 0xf;
	h = d2_LoadForm(0, 0, g_6a3f8c);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	io_AppendText((char*) (0x1afa));
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < 11; i++) {
		t = types[i];
		id = d2_AddElementToWindow((i % 3) * 0x60 + 0x64, (i / 3 * 5 + 5) * 0x10, t + 0x5a1, d2_CurrentWindowId);
		ids[i] = id;
		(*(int*)&((D2_CONTROL_TL*)d2_Controls)[id].value_05c) = 1;
		(*(int*)&((D2_CONTROL_TL*)d2_Controls)[id].flags_1d0) = 3;
		strcpy(((char*)&((D2_CONTROL_TL*)d2_Controls)[id] + 0xcc), g_14a5ad8[t]);
		(*(int*)&((D2_CONTROL_TL*)d2_Controls)[id].value_1cc) = 0x56;
		d2_AddToRadioGroup(list, id);
	}
	d2_DialogButtonAction = -1;
	while (main_RunFrameLoop(d2_ShowChooseProfessionDialog, flags) != 0) {
		d2_UpdateRadioGroup(list);
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < 11; i++) {
				if (d2_CurrentElementId == ids[i]) {
					(*(unsigned char*)&g_7e23e3) = gm_GetRangeStatId(types[i], 1);
					d2_DialogCloseRequested = 1;
					result = 1;
					break;
				}
			}
		}
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}
