/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_special_mission[];
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

unsigned short* gm_LookupEntityRecordById(int h);
int d2_LoadForm(int a, int b, int* c);
void d2_CenterDialogWindows(int h);
void d2_SetForm(int h, int on);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void (*cb)(int), int flags);
void d2_DestroyForm(int h);

/* ADDRESS: GOLDDETL 0x004a44a0 */
/* ADDRESS: GOLDDE 0x004b6040 */
void d2_ShowMissionDialog(int arg)
{
	int mode;
	unsigned short* p;
	int h;

	mode = 0;
	p = gm_LookupEntityRecordById(gm_ActiveMissionEntityId);
	h = d2_LoadForm(mode, mode, &(*(int*) str_special_mission));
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
