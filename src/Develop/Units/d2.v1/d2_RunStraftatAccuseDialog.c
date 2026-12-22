#include "Develop/DieGildeAddOn/command/command.h"

#include <string.h>
/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/he_message_header.h"
typedef struct {
	char f0[4];
	int f4;
	char pad[0x214];
} Slot5c06;

extern Slot5c06 gm_EntitySlotTable[];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_misc_perga_rolle[];

float gm_RandomFloat01(void);
int d2_CheckActionBlocker(void*, int);
int he_HasNoActiveAction0x88(void*, void*);
int CountMatchingStraftatEntries(int, unsigned short);
void io_FormatTextBuffer(void*, int, ...);
void d2_ShowModalMessageBox(char*, int);
int d2_LoadForm(int, int, void*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int main_RunFrameLoop(void*, int);
void cm_SendCopyEntityData(char* msg);
float gm_CalcSkillDuelScore(void*, unsigned short*, int);
void d2_DestroyForm(int);
void d2_UnusedProbe5c06(void);

/* ADDRESS: GOLDTL 0x005c06e0 */
/* ADDRESS: GOLDDETL 0x005a2b20 */
/* ADDRESS: GOLDDE 0x005b4c60 */
/* ADDRESS: GOLD 0x005b4db0 */
int d2_RunStraftatAccuseDialog(unsigned short* entityRecord)
{
	int result;
	int h2;
	int h1;
	int dlg;
	int r;
	int t;
	int ids[6];
	char ev[0xf8];
	float f;
	Slot5c06* me;

	result = 0;
	if (!entityRecord) {
		return 0;
	}
	if (*entityRecord == 0xffff) {
		return 0;
	}
	if (*entityRecord == gm_LocalPlayerSlot) {
		return 0;
	}
	if (!d2_CheckActionBlocker(gm_EntitySlotTable + gm_LocalPlayerSlot, 2)) {
		return 0;
	}
	if (!he_HasNoActiveAction0x88(entityRecord, gm_EntitySlotTable + gm_LocalPlayerSlot)) {
		char msg[0x200];
		io_FormatTextBuffer(msg, 0x409f, *entityRecord);
		d2_ShowModalMessageBox(msg, 0);
		return 0;
	}
	else {
		char text[0x400];
		me = gm_EntitySlotTable + gm_LocalPlayerSlot;
		r = CountMatchingStraftatEntries(*(int*) (entityRecord + 2), gm_LocalPlayerSlot);
		if (r <= 0) {
			io_FormatTextBuffer(text, 0x1756, *entityRecord);
			d2_ShowModalMessageBox(text, 0);
			return 0;
		}
		t = d2_CheckActionBlocker(gm_EntitySlotTable + gm_LocalPlayerSlot, 2);
		if (!t) {
			return t;
		}
		dlg = d2_LoadForm(0, 0, str_misc_perga_rolle);
		d2_CenterDialogWindows(dlg);
		d2_SetOverlayAnimation(0, 0);
		d2_SetForm(dlg, 1);
		t = io_AppendText((char*) (0x1759), r, (r != 1) + 0x1752, *entityRecord, *entityRecord);
		h1 = d2_GetWindowListItem(dlg, 1, t);
		h2 = d2_GetWindowListItem(dlg, 1, t + 1);
		memset(ids, 0xff, sizeof(ids));
		ids[0] = dlg;
		ids[1] = 2;
		ids[2] = 3;
		ids[3] = 4;
		ids[4] = 4;
		ids[5] = 0x13;
		d2_DrawLawCandidateStatus(ids);
		d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == h1) {
					cm_RequestModifyHealth(me->f4, -2);
					f = gm_CalcSkillDuelScore(me, entityRecord, 4);
					if (gm_RandomFloat01() + f >= 1.0f) {
						ev[4] = 0x2e;
						((HE_MESSAGE_HEADER*) ev)->f_8.s32 = *(int*) (entityRecord + 2);
						((HE_MESSAGE_HEADER*) ev)->f_c.s32 = -1;
						ev[0x36] = 2;
						*(int*) (ev + 0x5c) = me->f4;
						*(int*) (ev + 0x58) = *(int*) (entityRecord + 2);
						cm_SendCopyEntityData(ev);
						io_FormatTextBuffer(text, 0x175b, *entityRecord);
					}
					else {
						io_FormatTextBuffer(text, 0x175c, *entityRecord, *entityRecord);
					}
					d2_ShowModalMessageBox(text, 0);
					d2_DialogCloseRequested = 1;
					result = 1;
				}
				else if (d2_CurrentElementId == h2) {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunStraftatAccuseDialog, 0x677c7) != 0);
		d2_DestroyForm(dlg);
		return result;
	}
}
