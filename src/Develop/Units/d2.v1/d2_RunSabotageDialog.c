#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern float flt_0_05;
extern char str_misc_perga_rolle[];
extern char str_sabotage[];
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"

#include <string.h>

int gm_CalcPersonWealth(unsigned short id);
int gm_CalculateGebaeudeValue(void* obj, int n);
int gm_CheckEntityStock(void* slot, int value, unsigned char flag);
int gm_CheckPrivilege(int cmd, void* slot, unsigned int* list);
HE_ACTION_RECORD* he_StartHandlungSearch(int a, int b, int c, int d, int e);
HE_ACTION_RECORD* he_fn_Handlung(void);
int he_HasNoActiveEvent04b(void* a, void* b);
int he_HasNoActiveAction0x2e(void* a, void* b);
int he_HasNoActiveAction0x62(void* a);
int he_HasNoActiveAction0x88(void* a, void* b);
void io_FormatTextBuffer(char* buf, int id, ...);
void d2_ShowModalMessageBox(char* buf, int flag);
int d2_LoadForm(int a, int b, char* name);
void d2_CenterDialogWindows(int dlg);
void d2_SetForm(int dlg, int flag);
void d2_SetOverlayAnimation(int a, int b);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int dlg, int a, int b);
int main_RunFrameLoop(void* handler_fn, int flags);
void cm_SendLogAction(char* s);
void cm_SendCopyEntityData(char* msg);
void cm_SendTraceEnd(char* s);
void d2_DestroyForm(int dlg);

/* ADDRESS: GOLDTL 0x005bf0d0 */
/* ADDRESS: GOLD 0x005b3780 */
/* ADDRESS: GOLDDE 0x005b3630 */
/* ADDRESS: GOLDDETL 0x005a1510 */
int d2_RunSabotageDialog(unsigned short* obj, unsigned char* record)
{
	unsigned int count;
	unsigned int ids[6];
	char ev[0x100];
	char text2[0x80];
	char text[0x400];
	unsigned int slots[0x88];
	unsigned int idx;
	int value;
	int evid;
	int dlg;
	HE_ACTION_RECORD* entity;

	count = 0;
	if (record == 0 || *(unsigned short*) (record + 0x27) == 0xffff) {
		return 0;
	}
	memset(slots, 0, sizeof(slots));
	idx = *(unsigned short*) ((int) &gm_LocalPlayerSlot);
	slots[0] = 1;
	value =
		((float) gm_CalcPersonWealth(*(unsigned short*) ((int) &gm_EntitySlotTable + idx * 0x21c)) * *&flt_0_02 +
		 (float) gm_CalculateGebaeudeValue(record, 100) * *&flt_0_05);
	if (gm_CheckPrivilege(
			0x1b,
			(void*) ((int) &gm_EntitySlotTable + *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
			slots
		) &
		2) {
		value = value / 2;
	}
	if (gm_CheckEntityStock(
			(void*) ((int) &gm_EntitySlotTable + *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
			value,
			gm_ActiveTownIndex
		) == 0) {
		return 0;
	}
	entity = he_StartHandlungSearch(2, 2, *(unsigned short*) ((int) &gm_LocalPlayerSlot), 0, 0x19);
	while (entity != 0) {
		if (entity->f_ac.s32 == *(int*) (record + 1)) {
			io_FormatTextBuffer(text, 0x1702, *(unsigned short*) (record + 0x27), record);
			d2_ShowModalMessageBox(text, 0);
			return 0;
		}
		entity = he_fn_Handlung();
	}
	if (he_HasNoActiveEvent04b(
			obj,
			(void*) ((int) &gm_EntitySlotTable + *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c)
		) == 0) {
		io_FormatTextBuffer(text, 0x1703, *(unsigned short*) (record + 0x27), record);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	if (he_HasNoActiveAction0x2e(
			obj,
			(void*) ((int) &gm_EntitySlotTable + *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c)
		) == 0) {
		io_FormatTextBuffer(text, 0x1704, *obj);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	if (he_HasNoActiveAction0x62(record) == 0) {
		io_FormatTextBuffer(ev, 0x1705, record);
		d2_ShowModalMessageBox(ev, 0);
		return 0;
	}
	if (he_HasNoActiveAction0x88(
			obj,
			(void*) ((int) &gm_EntitySlotTable + *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c)
		) == 0) {
		io_FormatTextBuffer(text, 0x409f, *obj);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	dlg = d2_LoadForm(0, 0, (char*) &str_misc_perga_rolle);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	evid = d2_GetWindowListItem(
		dlg,
		1,
		io_AppendText((char*) (0x1700), 0x1711, value, *(unsigned short*) (record + 0x27), *record * 0xe + 0x48e)
	);
	/* The native 0x1705 text and later packet share ev. */
	memset(ids, 0xff, 6 * sizeof(unsigned int));
	ids[0] = dlg;
	ids[1] = 2;
	ids[2] = 3;
	ids[3] = 4;
	ids[4] = 2;
	ids[5] = 0x18;
	d2_DrawLawCandidateStatus(ids);
	while (main_RunFrameLoop((void*) d2_RunSabotageDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == D2_ACTION_CONFIRM && evid != -1 && d2_CurrentElementId == evid) {
			ev[4] = 0x19;
			((HE_MESSAGE_HEADER*) ev)->f_8.s32 = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
			((HE_MESSAGE_HEADER*) ev)->f_c.s32 = *(int*) (d2_VisitedBuilding + 1);
			ev[0x36] = 1;
			*(int*) (ev + 0x7c) = value;
			*(int*) (ev + 0x58) = *(int*) (record + 1);
			cm_SendLogAction((char*) &str_sabotage);
			cm_SendCopyEntityData(ev);
			cm_SendTraceEnd((char*) &str_sabotage);
			io_FormatTextBuffer(text2, 0x1701, *(unsigned short*) (record + 0x25), *record * 0xe + 0x48e);
			d2_ShowModalMessageBox(text2, 0);
			d2_DialogCloseRequested = 1;
			count = 1;
		}
	}
	d2_DestroyForm(dlg);
	return count;
}
