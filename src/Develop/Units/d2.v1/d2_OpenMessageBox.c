/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int d2_LoadForm(int, int, const char*);
void d2_CenterDialogWindows(int);
int io_AppendText(char*, ...);
void main_RunFrameLoop(int, int);

/* ADDRESS: GOLDDETL 0x0050fb80 */
/* ADDRESS: GOLDDE 0x00521900 */
int d2_OpenMessageBox(int a, char flags)
{
	int h;

	if (flags & 0x10) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	}
	else if (flags & 0x20) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_VERY_BIG");
	}
	else {
		h = d2_LoadForm(0, 0, "misc\\Messagebox");
	}
	d2_CenterDialogWindows(h);
	io_AppendText((char*) (a));
	main_RunFrameLoop(0, main_LoopFlags);
	return h;
}
