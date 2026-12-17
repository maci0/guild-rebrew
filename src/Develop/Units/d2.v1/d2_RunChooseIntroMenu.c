/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char str_menu_choosecharacter_intro[];
extern unsigned char io_OptDifficultyLevel;
extern char io_LastKeyScancode;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_GetWindowListItem(int, int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(int (*)(void), int);
int d2_CreateRadioGroup(int, ...);
void d2_UpdateRadioGroup(int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void d2_CenterTopLevelWindows(int);
void d2_FreeWindowSlot(int);
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_DestroyForm d2_FreeWindowSlot
#define str_menu_choosecharacter_intro ((char*) 0x6251d4)
#define io_OptDifficultyLevel (*(unsigned char*) 0x6f366a)
#define INTRO_MENU_ACCEPT_ACTION 0
#else
#define INTRO_MENU_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDDETL 0x005254c0 */
int d2_RunChooseIntroMenu(void)
{
	int option1;
	int option2;
	int option3;
	int option4;
	int result;
	int h;
	int s;
	int option0;
	int list;

	result = 0;
	h = d2_LoadForm(0, 0, str_menu_choosecharacter_intro);
	d2_CenterDialogWindows(h);
	gm_DifficultyLevel = io_OptDifficultyLevel;
	s = io_AppendText((char*) (0x1abf));
	option0 = d2_GetWindowListItem(h, 0, s);
	option1 = d2_GetWindowListItem(h, 0, s + 1);
	option2 = d2_GetWindowListItem(h, 0, s + 2);
	option3 = d2_GetWindowListItem(h, 0, s + 3);
	option4 = d2_GetWindowListItem(h, 0, s + 4);
	list = d2_CreateRadioGroup(6, option0, option1, option2, option3, option4, d2_GetWindowListItem(h, 0, s + 5));
	d2_SelectRadioGroup(list, gm_DifficultyLevel);
	while (main_RunFrameLoop(d2_RunChooseIntroMenu, 0xc6) != 0) {
		d2_UpdateRadioGroup(list);
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			result = 0;
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == INTRO_MENU_ACCEPT_ACTION || io_LastKeyScancode == 0x1c) {
			if (d2_CurrentElementId == option0) {
				gm_DifficultyLevel = 0;
			}
			else if (d2_CurrentElementId == option1) {
				gm_DifficultyLevel = 1;
			}
			else if (d2_CurrentElementId == option2) {
				gm_DifficultyLevel = 2;
			}
			else if (d2_CurrentElementId == option3) {
				gm_DifficultyLevel = 3;
			}
			else if (d2_CurrentElementId == option4) {
				gm_DifficultyLevel = 4;
			}
			result = 1;
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	io_OptDifficultyLevel = gm_DifficultyLevel;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}
