typedef struct {
	int x0;
	char pad4[0x14];
} Law;
/* SIZE 0x18 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int amt_FindOfficeSlotByType(int, Law*);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/aemter.h"
/* clang-format on */
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005bc410 */
/* ADDRESS: GOLDDE 0x005ce7f0 */
int d2_ShowExpelWorkersDialog(char* e)
{
	Law x;
	int r;
	int dlg;
	int id;
	int ok;
	int cancel;

	r = 0x22;
	if (e[2] != 6 && e[2] != 7) {
		return 0x20;
	}
	if (amt_FindOfficeSlotByType(*(unsigned char*) (e + 0x166), &x) == 0) {
		return 0x40;
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\arbeiter_ausweisen");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1e24), (e[9] != 0 ? 0x27b : 0x253) + *(unsigned char*) (e + 0x166));
	id = io_AppendText((char*) (0x1e25));
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				amt_SendOfficeCommand(x.x0, 0, 0, gm_GameTimeHour > 13 ? 0xff : 3, 0xff);
				r = 0x90;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowExpelWorkersDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}
