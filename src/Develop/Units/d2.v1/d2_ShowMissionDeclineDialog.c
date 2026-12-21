/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char str_special_mission[];
extern char str_N[];
extern int io_RightButtonReleased;

int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
void io_AppendText(int);
int main_RunFrameLoop(void*, int);

/* ADDRESS: GOLDDE 0x004b58b0 */
void d2_ShowMissionDeclineDialog(int flags)
{
	int h;

	h = d2_LoadForm(0, 0, str_special_mission);
	d2_CenterTopLevelWindows(h);
	d2_SetForm(h, 1);
	io_AppendText(0x1b99);
	io_AppendText((int) str_N);
	d2_SetForm(h, 2);
	io_AppendText(0x7d);
	flags |= 0x80;
	while (main_RunFrameLoop(d2_ShowMissionDeclineDialog, flags) != 0) {
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_FreeWindowSlot(h);
}
