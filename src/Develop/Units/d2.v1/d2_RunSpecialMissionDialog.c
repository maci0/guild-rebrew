/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* Value of d2_DialogButtonAction for the confirming button. */
#ifdef REBREW_GOLD
#define DIALOG_ACTION_CONFIRM 0
#else
#define DIALOG_ACTION_CONFIRM 2
#endif

/* ADDRESS: GOLDDETL 0x004a3d10 */
/* ADDRESS: GOLDDE 0x004b58b0 */
void d2_RunSpecialMissionDialog(int flags)
{
	int form;

	form = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(form);
	d2_SetForm(form, 1);
	io_AppendText((char*) (0x1b99));
	io_AppendText("$N");
	d2_SetForm(form, 2);
	io_AppendText((char*) (0x7d));
	flags |= 0x80;
	while (main_RunFrameLoop(d2_RunSpecialMissionDialog, flags) != 0) {
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == DIALOG_ACTION_CONFIRM) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(form);
}
