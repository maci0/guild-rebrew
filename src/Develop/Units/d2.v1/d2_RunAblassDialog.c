#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>

void gs_ClearTargetStraftaten(int a, int b);
int gm_CalcPersonWealth(unsigned short);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int gm_HasActiveSpecialObject(char*, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int gm_CheckEntityStock(char*, int, char);
int cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);
int cm_RequestMoveCredits(int, int, char, int);
void he_NotifyAblassPurchase(char*, char*, char*, int, int);
void io_FormatTextBuffer(char*, int, ...);
int d2_ShowModalMessageBox(char*, int);
void d2_DestroyForm(int);
int main_RunFrameLoop(void*, int);
void cm_StepCommandQueue(void);

#define ABLASS_FORM "Locations\\Kirche\\Ablass2"
#if defined(REBREW_GOLD)
void d2_UpdateWindowSpriteBounds(int);
#define ABLASS_ENTITY(n) (&((ENTITY_SLOT*) gm_EntitySlotTable)[n])
#define ABLASS_ID(n) (ABLASS_ENTITY(n)->entity_id.s32)
#define ABLASS_BOUNDS d2_UpdateWindowSpriteBounds
#else
#define ABLASS_ENTITY(n) (&((ENTITY_RECORD*) gm_EntitySlotTable)[n])
#define ABLASS_ID(n) (*(int*) ((char*) ABLASS_ENTITY(n) + 4))
#define ABLASS_BOUNDS d2_InitWindowBounds
#endif
#define ABLASS_OWNER (((BUILDING_RECORD*) churchBuilding)->slot_index.u16)

/* Church indulgence ("Ablass") dialog: offers the indulgence for the current
 * player and, once bought, continues with the results screen. */
/* ADDRESS: GOLD 0x005a20c0 */
/* ADDRESS: GOLDTL 0x005ab3e0 */
/* ADDRESS: GOLDDETL 0x0058fef0 */
void d2_RunAblassDialog(int churchBuilding, int message)
{
	char text[0x200];
	ENTITY_SLOT* rec;
	int count;
	int kind;
	int cost;
	int dlg;
	int item;
	int sel;
	int val;
	int changed;
	float scale;
	float factor;

	item = -1;
	cost = 0;
	count = gm_CountStraftatenForEntity(ABLASS_ID(gm_LocalPlayerSlot));
	kind = gm_SumStraftatSeverity(ABLASS_ID(gm_LocalPlayerSlot));
	if (kind != 0) {
		scale = (float) gm_CalcPersonWealth(gm_LocalPlayerSlot) * 0.005f;
		factor = 1.5f;
		if (ABLASS_OWNER != gm_LocalPlayerSlot) {
			factor = (200.0f - gm_CalcEntityFavor(gm_LocalPlayerSlot, ABLASS_OWNER, 1)) * 0.01f;
		}
		cost = ((float) kind * factor * scale);
		cost =
			(((cost * 0.1) > 3200.0 ? (cost * 0.1) : 3200.0) < 320000.0
				 ? ((cost * 0.1) > 3200.0 ? (cost * 0.1) : 3200.0)
				 : 320000.0);
		if (gm_HasActiveSpecialObject((char*) ABLASS_ENTITY(gm_LocalPlayerSlot), 0x2c6) != 0) {
			cost = cost / 2;
		}
	}
	dlg = d2_LoadForm(0, 0, ABLASS_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	ABLASS_BOUNDS(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1960));
	if (cost > 0) {
		io_AppendText((char*) (0x1962), count, cost);
		d2_SetForm(dlg, 2);
		item = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x1963)));
	}
	else {
		io_AppendText((char*) (0x1961), gm_LocalPlayerSlot);
	}
	d2_DialogButtonAction = -1;
	changed = 0;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (
			d2_DialogButtonAction != -1 && d2_CurrentElementId == item &&
			gm_CheckEntityStock((char*) ABLASS_ENTITY(gm_LocalPlayerSlot), cost, gm_ActiveTownIndex) != 0
		) {
			rec = (ENTITY_SLOT*) ABLASS_ENTITY(gm_LocalPlayerSlot);
			cm_BeginPacketFieldDelta((char*) rec, rec->entity_id.s32);
			cm_AppendPacketFieldValue(4, 1, 0x1ac, &cost);
			cm_RequestChangeAttribute();
			gs_ClearTargetStraftaten(rec->entity_id.s32, count);
			if (ABLASS_OWNER != 0xffff && ABLASS_OWNER != gm_LocalPlayerSlot) {
				val = (cost / log10((float) cost));
				cm_RequestMoveCredits(-1, rec->entity_id.s32, gm_ActiveTownIndex, cost);
				sel = cm_RequestMoveCredits(ABLASS_ID(ABLASS_OWNER), -1, gm_ActiveTownIndex, val);
				he_NotifyAblassPurchase(
					(char*) rec,
					(char*) ABLASS_ENTITY(ABLASS_OWNER),
					(char*) churchBuilding,
					val,
					cost
				);
			}
			else {
				sel = cm_RequestMoveCredits(-1, rec->entity_id.s32, gm_ActiveTownIndex, cost);
			}
			if (sel != -1) {
				do {
					if (cm_GetCommandStatus(sel) != 0) {
						break;
					}
					cm_StepCommandQueue();
				} while (1);
			}
			io_FormatTextBuffer(text, 0x1964, rec->f_1ac, gm_GetKircheRank(gm_LocalPlayerSlot, 0));
			d2_ShowModalMessageBox(text, 0x100);
			changed = 1;
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunAblassDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	if (changed) {
		d2_ShowKircheTop5();
	}
	else {
		d3_EndCameraAndUiMode();
	}
}
