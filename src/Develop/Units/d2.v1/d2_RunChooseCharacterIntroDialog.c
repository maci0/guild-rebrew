#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_menu_choosecharacter_intro[];
extern signed char gm_SelectedMissionIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char io_LastKeyScancode;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_DialogButtonAction;

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(int (__cdecl*)(void), int);
int __cdecl d2_CreateRadioGroup(int, ...);
void __cdecl d2_UpdateRadioGroup(int);
void __cdecl d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void __cdecl d2_CenterTopLevelWindows(int);
void __cdecl d2_FreeWindowSlot(int);
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_CreateRadioGroup ((int (__cdecl*)(int, ...))0x46c480)
#define str_menu_choosecharacter_intro ((char*)0x6251d4)
#define gm_SelectedMissionIndex (*(signed char*)0x624588)
#define io_LastKeyScancode (*(char*)0x1468410)
#define io_RightButtonReleased (*(int*)0x14673a0)
#define d2_DialogCloseRequested (*(int*)0x6f22a0)
#define d2_DialogButtonAction (*(int*)0xf8a668)
#define CHARACTER_INTRO_ACCEPT_ACTION 0
#else
#define CHARACTER_INTRO_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDDE 0x005253c0 */
int __cdecl d2_RunChooseCharacterIntroDialog(void)
{
	int result;
	int h;
	int s;
	int a;
	int list;

	result = 0;
	h = d2_LoadForm(0, 0, str_menu_choosecharacter_intro);
	d2_CenterDialogWindows(h);
	io_AppendText((char*) (0x1adf));
	if ((*(char*)&gm_SelectedMissionIndex) != -1) {
		io_AppendText((char*) (0x1ae0));
	}
	s = io_AppendText((char*) (0x1ae1));
	a = d2_GetWindowListItem(h, 0, s);
	list = d2_CreateRadioGroup(2, a, d2_GetWindowListItem(h, 0, s + 1));
	while (main_RunFrameLoop(d2_RunChooseCharacterIntroDialog, 0xc6) != 0) {
		d2_UpdateRadioGroup(list);
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			result = -1;
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == CHARACTER_INTRO_ACCEPT_ACTION || io_LastKeyScancode == 0x1c) {
			result = 1;
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}
