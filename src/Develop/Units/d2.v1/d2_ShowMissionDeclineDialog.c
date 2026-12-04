#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_special_mission[];
extern char str_N[];
extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
extern int d2_DialogCloseRequested;

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetForm(int, int);
void __cdecl io_AppendText(int);
int __cdecl main_RunFrameLoop(void*, int);

void __cdecl d2_ShowMissionDeclineDialog(int flags)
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
		if (io_RightButtonReleased != 0)
			d2_DialogCloseRequested = 1;
		else if (d2_DialogButtonAction == 0)
			d2_DialogCloseRequested = 1;
	}
	d2_FreeWindowSlot(h);
}
