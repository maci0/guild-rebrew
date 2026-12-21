#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_berufe_meisterbrief_1[];
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
/* ADDRESS: GOLD 0x5c27f0 */

/* ADDRESS: GOLDDETL 0x005b0430 */
/* ADDRESS: GOLD 0x005c27f0 */
/* ADDRESS: GOLDDE 0x005c26a0 */
void d2_ShowMeisterbriefPendingDialog(void)
{
	int h;

	h = d2_LoadForm(0, 0, str_berufe_meisterbrief_1);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	io_AppendText((char*) 0x1949);
	io_AppendText((char*) 0x194e);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_ShowMeisterbriefPendingDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
}
