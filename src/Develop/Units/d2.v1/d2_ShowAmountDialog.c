/* clang-format off */
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_CreateWindow(int, int, int, int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
int main_RunFrameLoop(void*, int);
void d2_CloseWindow(int);

/* ADDRESS: GOLDDETL 0x00521af0 */
/* ADDRESS: GOLDDE 0x00533740 */
void d2_ShowAmountDialog(void)
{
	int w;
	int t;

	d2_DirtyMinX = 0;
	d2_DirtyMaxX = 1;
	d2_DirtyMaxY = 1;
	d2_DirtyMinY = 2;
	w = d2_CreateWindow(0x20, 0x60, 0x26c, 0x190, 0x15);
	t = d2_GetWindowListItem(-1, w, io_AppendText("$3ABetrag:%m"));
	d2_SetElementValue(t, 0, 0x2710, 0);
	while (main_RunFrameLoop((void*) d2_ShowAmountDialog, 0x24087) != 0) {
		if (io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_CloseWindow(w);
}
