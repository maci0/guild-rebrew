/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern char str_panel_useobj[];

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
/* ADDRESS: GOLD 0x5cf970 */

/* ADDRESS: GOLDDETL 0x005bd430 */
/* ADDRESS: GOLD 0x005cf970 */
/* ADDRESS: GOLDDE 0x005cf820 */
void d2_ShowUseObjDialog(char* text)
{
	int h;

	h = d2_LoadForm(0, 0, str_panel_useobj);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText("%s", text);
	d2_SetOverlayAnimation(0, 0);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_ShowUseObjDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
}
