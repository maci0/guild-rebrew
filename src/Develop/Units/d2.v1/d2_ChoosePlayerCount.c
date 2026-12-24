#if !defined(REBREW_GOLD)
unsigned char gm_PlayerCount = 1;
#endif
/* clang-format off */
extern unsigned char gm_PlayerCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_GetWindowListItem(int, int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(int (*)(void), int);
unsigned char d2_GetControlValue(int);
void d2_SetFormVisibility(int, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
#define COUNT_CENTER d2_CenterDialogWindows
#define COUNT_DESTROY d2_DestroyForm
#define COUNT_ACCEPT_ACTION 0
#define COUNT_INITIAL_VALUE (*(int*) &gm_PlayerCount & 0xff)
#else
#define COUNT_CENTER d2_CenterDialogWindows
#define COUNT_DESTROY d2_DestroyForm
#define COUNT_ACCEPT_ACTION 2
#define COUNT_INITIAL_VALUE ((unsigned char) (*(int*) &gm_PlayerCount))
#endif
/* ADDRESS: GOLDDETL 0x00520b80 */
/* ADDRESS: GOLD 0x00532850 */
/* ADDRESS: GOLDDE 0x005327e0 */
int d2_ChoosePlayerCount(void)
{
	int result;
	int h;
	int d;
	unsigned char mode;

	result = 0;
	h = d2_LoadForm(0, 0, "Menu\\CHOOSE_PLAYERCOUNT");
	COUNT_CENTER(h);
	d = d2_GetWindowListItem(h, 0, 0);
	mode = *(unsigned char*) &(*(int*) &gm_PlayerCount);
	*(unsigned char*) &(*(int*) &gm_PlayerCount) = 2;
	if (mode >= 2) {
		*(unsigned char*) &(*(int*) &gm_PlayerCount) = mode;
	}
	d2_SetElementValue(d, 2, 8, COUNT_INITIAL_VALUE);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1ab5));
	d2_SetForm(h, 2);
	io_AppendText("%s$A%s", 0x7d, 0x7e);
	while (main_RunFrameLoop(d2_ChoosePlayerCount, 0x24087) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == COUNT_ACCEPT_ACTION) {
			*(unsigned char*) &(*(int*) &gm_PlayerCount) = d2_GetControlValue(d);
			d2_SetFormVisibility(h, 0);
			result = 1;
			d2_DialogCloseRequested = 1;
		}
	}
	if (h != -1) {
		COUNT_DESTROY(h);
	}
	return result;
}
#undef COUNT_CENTER
#undef COUNT_DESTROY
#undef COUNT_ACCEPT_ACTION
#undef COUNT_INITIAL_VALUE
