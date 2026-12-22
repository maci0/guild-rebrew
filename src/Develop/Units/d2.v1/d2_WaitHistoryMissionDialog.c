/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char str_special_mission[];
extern int gm_MissionJobs;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */
extern char gm_EntitySlotTable[];
extern int gm_ActiveMissionEntityId;
extern int main_ExitGameLoopFlag;
extern signed char gm_SelectedMissionIndex;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

int gm_LookupMissionSpec(int);
char* d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(char*);
void d2_SetForm(char*, int);
void d2_RunMissionBriefingDialog(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(char*);
void d2_WaitHistoryMissionDialog(int);

/* ADDRESS: GOLDTL 0x004b60e0 */
/* ADDRESS: GOLDDETL 0x004a4370 */
/* ADDRESS: GOLDDE 0x004b5f10 */
/* ADDRESS: GOLD 0x004b5f10 */
void d2_WaitHistoryMissionDialog(int flags)
{
	unsigned short* tab;
	char* obj;
	int tag;
	int v;
	int r;

	r = 0;
	tab = (unsigned short*) ((int) &gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c);
	tag = gm_LookupMissionSpec(gm_MissionJobs);
	obj = d2_LoadForm(0, 0, (char*) &str_special_mission);
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 0);
	v = (flags & 0xfffffff6) | 0x100;
	d2_RunMissionBriefingDialog(tag, v);
	d2_SetForm(obj, 1);
	io_AppendText((char*) (0x1b95), *tab);
	d2_DialogButtonAction = -1;
	for (;;) {
		if (gm_ActiveMissionEntityId == -1) {
			if (main_ExitGameLoopFlag != 0) {
				r = 3;
			}
			else {
				r = (gm_SelectedMissionIndex != 5) + 1;
			}
			d2_DialogCloseRequested = 1;
		}
		if (!main_RunFrameLoop((int) d2_WaitHistoryMissionDialog, v | 0x80)) {
			break;
		}
	}
	d2_DestroyForm(obj);
	if (r == 1) {
		d2_ShowMissionSpecDialog(gm_MissionJobs, v);
		return;
	}
	if (r == 2) {
		d2_RunSpecialMissionDialog(v);
		return;
	}
	if (r == 3) {
		main_ExitToGameLoop(v);
		return;
	}
}
