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
extern int d2_DialogButtonAction;
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_CurrentElementId;
extern char g_6ac494[];

float __cdecl gm_RandomFloat01(void);
int __cdecl d2_CheckActionBlocker(void*, int);
int __cdecl he_HasNoActiveAction0x88(void*, void*);
int __cdecl CountMatchingStraftatEntries(int, unsigned short);
void __cdecl io_FormatTextBuffer(void*, int, ...);
void __cdecl d2_ShowModalMessageBox(char*, int);
int __cdecl d2_LoadForm(int, int, void*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl cm_SendCopyEntityData(char* msg);
void __cdecl cm_RequestModifyHealth(int id, int k);
float __cdecl gm_CalcSkillDuelScore(void*, unsigned short*, int);
void __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x005c06e0 */
/* ADDRESS: GOLDDE 0x005a2b20 */
int __cdecl d2_RunStraftatAccuseDialog(unsigned short* entityRecord)
{
	int result;
	int h1;
	int h2;
	int dlg;
	int r;
	int t;
	int ids[6];
	char text[0x400];
	char ev[0xf8];
	float f;
	Slot5c06* me;

	result = 0;
	if (!entityRecord)
		goto none;
	if (*entityRecord == 0xffff)
		goto none;
	if (*entityRecord == gm_LocalPlayerSlot)
		goto none;
	if (!d2_CheckActionBlocker(&gm_EntitySlotTable[gm_LocalPlayerSlot], 2))
		return 0;
	if (!he_HasNoActiveAction0x88(entityRecord, &gm_EntitySlotTable[gm_LocalPlayerSlot])) {
		io_FormatTextBuffer(text, 0x409f, *entityRecord);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	me = &gm_EntitySlotTable[gm_LocalPlayerSlot];
	r = CountMatchingStraftatEntries(*(int*) (entityRecord + 2), gm_LocalPlayerSlot);
	if (r <= 0) {
		io_FormatTextBuffer(text, 0x1756, *entityRecord);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	if (!d2_CheckActionBlocker(&gm_EntitySlotTable[gm_LocalPlayerSlot], 2))
		return 0;
	dlg = d2_LoadForm(0, 0, g_6ac494);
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
		} else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == h1) {
				cm_RequestModifyHealth(me->f4, -2);
				f = gm_CalcSkillDuelScore(me, entityRecord, 4);
				if (gm_RandomFloat01() + f >= 1.0f) {
					ev[4] = 0x2e;
					((HE_MESSAGE_HEADER*) ev)->f_8.s32 = *(int*) (entityRecord + 2);
					((HE_MESSAGE_HEADER*) ev)->f_c = -1;
					ev[0x36] = 2;
					*(int*) (ev + 0x5c) = me->f4;
					*(int*) (ev + 0x58) = *(int*) (entityRecord + 2);
					cm_SendCopyEntityData(ev);
					io_FormatTextBuffer(text, 0x175b, *entityRecord);
				} else {
					io_FormatTextBuffer(text, 0x175c, *entityRecord, *entityRecord);
				}
				d2_ShowModalMessageBox(text, 0);
				d2_DialogCloseRequested = 1;
				result = 1;
			} else if (d2_CurrentElementId == h2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunStraftatAccuseDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return result;
none:
	return 0;
}
