#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int io_RightButtonReleased;

int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
void io_AppendText(int);
int main_RunFrameLoop(void*, int);

/* ADDRESS: GOLDDE 0x004b58b0 */
void d2_RunSpecialMissionDialog(int flags)
{
	int h;

	h = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText(0x1b99);
	io_AppendText((int) "$N");
	d2_SetForm(h, 2);
	io_AppendText(0x7d);
	flags |= 0x80;
	while (main_RunFrameLoop(d2_RunSpecialMissionDialog, flags) != 0) {
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}
#else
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

/* ADDRESS: GOLDDETL 0x004a3d10 */
void d2_RunSpecialMissionDialog(int flags)
{
	int h;

	h = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1b99));
	io_AppendText("$N");
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x7d));
	flags |= 0x80;
	while (main_RunFrameLoop(d2_RunSpecialMissionDialog, flags) != 0) {
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 2) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}
#endif
