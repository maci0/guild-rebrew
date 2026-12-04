#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_special_mission[];
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

unsigned short* __cdecl gm_LookupEntityRecordById(int h);
int __cdecl d2_LoadForm(int a, int b, int* c);
void __cdecl d2_CenterDialogWindows(int h);
void __cdecl d2_SetForm(int h, int on);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void (__cdecl* cb)(int), int flags);
void __cdecl d2_DestroyForm(int h);

/* ADDRESS: GOLDDE 0x004a44a0 */
void __cdecl d2_ShowMissionDialog(int arg)
{
	int mode;
	unsigned short* p;
	int h;

	mode = 0;
	p = gm_LookupEntityRecordById(gm_ActiveMissionEntityId);
	h = d2_LoadForm(mode, mode, &(*(int*)str_special_mission));
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1b97), *p, *p);
	d2_DialogButtonAction = -1;
	do {
		if (gm_ActiveMissionEntityId == -1) {
			mode = (main_ExitGameLoopFlag != 0) + 1;
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_ShowMissionDialog, arg | 0x80) != 0);
	d2_DestroyForm(h);
	if (mode == 2) {
		main_ExitToGameLoop(arg);
	}
}
