

extern char g_681130[];
extern char g_68112c[];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x004a3d10 */
void __cdecl d2_RunSpecialMissionDialog(int flags)
{
	int h;

	h = d2_LoadForm(0, 0, g_681130);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1b99));
	io_AppendText((char*) ((int) g_68112c));
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x7d));
	flags |= 0x80;
	while (main_RunFrameLoop(d2_RunSpecialMissionDialog, flags) != 0) {
		if (io_RightButtonReleased != 0)
			d2_DialogCloseRequested = 1;
		else if (d2_DialogButtonAction == 2)
			d2_DialogCloseRequested = 1;
	}
	d2_DestroyForm(h);
}
