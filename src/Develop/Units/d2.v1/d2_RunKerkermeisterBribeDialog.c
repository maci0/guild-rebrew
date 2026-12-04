/* Master-dialog message loop: reads the 0x11 request packet, resolves the
   object, shows the 0x6ab180 dialog and forwards the 0x39 reply while
   main_RunFrameLoop keeps the loop alive. */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
int __cdecl amt_FindOfficeSlotByType(int, void*);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl d2_ShowModalMessageBox(int, int);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, int, int);
int __cdecl io_FormatTextBuffer(char*, int, ...);
void* __cdecl d2_LoadForm(int, int, void*);
void __cdecl d2_CenterDialogWindows(void*);
void __cdecl d2_DestroyForm(void*);
void __cdecl d2_SetForm(void*, int);
int __cdecl d2_GetWindowListItem(void*, int, int);
void __cdecl d2_CreateGuiWindow(int, int, int, int);
void __cdecl d2_SetOverlayAnimation(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl gm_SumSlotTreasury(int);
int __cdecl gm_AmountToUnits(int, char);
int __cdecl gm_ConvertUnitsToAmount(int, char);
int __cdecl d2_GetControlValue(int);
void __cdecl cm_SendLogAction(void*);
void __cdecl cm_SendTraceEnd(void*);
void __cdecl cm_RequestMoveCredits(int, int, char, int);
void __cdecl cm_SendCopyEntityData(void*);
int __cdecl main_RunFrameLoop(void*, int);

typedef struct Dlg005ad000 {
	int ctl;
	char pkt[0x910];
} Dlg005ad000;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#if defined(REBREW_GOLD)
#define ADDR_6AB180 0x62c040
#define ADDR_6AB168 0x62c028
#define BRIBE_MESSAGE (*(int*) 0x1440894)
#define BRIBE_ENTITY_ID(i) (((ENTITY_SLOT*) 0x770b80)[i].entity_id.s32)
#define BRIBE_VALUE d2_SetElementValue
#define BRIBE_CALLBACK 0x5a3ce0
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x591b10: addresses read from its body (D18) */
#define ADDR_6AB180 0x6552f8
#define ADDR_6AB168 0x6552e0
#else
#define ADDR_6AB180 0x6ab180
#define ADDR_6AB168 0x6ab168
#endif
#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLDDE)
#define BRIBE_MESSAGE (*(int*) 0x1450954)
#define BRIBE_CALLBACK 0x591b10
#else
#define BRIBE_MESSAGE (*(int*) 0x14ab9f4)
#define BRIBE_CALLBACK 0x5ad000
#endif
#define BRIBE_ENTITY_ID(i) (*(int*) ((unsigned long)&gm_EntityIdField + (i) * 0x21c))
#define BRIBE_VALUE d2_SetElementValue
#endif
/* ADDRESS: GOLDTL 0x005ad000 */
/* ADDRESS: GOLDDE 0x00591b10 */
/* ADDRESS: GOLD 0x005a3ce0 */
void __cdecl d2_RunKerkermeisterBribeDialog(char* building)
{
	Dlg005ad000 msg;
	ENTITY_SLOT* obj;
	void* dlg;
	int ctl1;
	int ctl2;
	int h;
	int id;

	if (amt_FindOfficeSlotByType(0x11, msg.pkt) == 0) {
		return;
	}
	obj = gm_LookupEntityRecordById(*(int*) (msg.pkt + 4));
	if (obj == 0) {
		d2_ShowModalMessageBox(BRIBE_MESSAGE, 0);
		d3_EndCameraAndUiMode();
		return;
	}
	if (he_StartHandlungSearch(2, 0, 0x39, 2, *&gm_LocalPlayerSlot) != 0) {
		io_FormatTextBuffer(msg.pkt + 0x110, 0x19b6, obj->entity_index.u16);
		d2_ShowModalMessageBox((int) (msg.pkt + 0x110), 0);
		d3_EndCameraAndUiMode();
		return;
	}
	dlg = d2_LoadForm(0, 0, (void*) ADDR_6AB180);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	h = *&gm_ActiveTownIndex;
	id = io_AppendText((char*) (0x19b1), h, h, obj->entity_index.u16);
	ctl1 = d2_GetWindowListItem(dlg, 1, id);
	ctl2 = d2_GetWindowListItem(dlg, 1, id + 1);
	msg.ctl = ctl2;
	h = gm_SumSlotTreasury(*&gm_LocalPlayerSlot);
	BRIBE_VALUE(ctl1, 0x96,
	             gm_AmountToUnits(h, *&gm_ActiveTownIndex), 0xfa);
	d2_SetOverlayAnimation(0, 0);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (*&d2_DialogButtonAction != -1 && msg.ctl == d2_CurrentElementId) {
			*(int*) (msg.pkt + 0x20) = obj->entity_id.s32;
			*(msg.pkt + 0x1c) = 0x39;
			*(int*) (msg.pkt + 0x24) = -1;
			*(msg.pkt + 0x4e) = 9;
			*(int*) (msg.pkt + 0x74) = obj->entity_id.s32;
			*(int*) (msg.pkt + 0x70) = BRIBE_ENTITY_ID(gm_LocalPlayerSlot);
			h = *&gm_ActiveTownIndex;
			*(int*) (msg.pkt + 0x78) = gm_ConvertUnitsToAmount(
			    d2_GetControlValue(ctl1), h);
			cm_SendLogAction((void*) ADDR_6AB168);
			cm_RequestMoveCredits(obj->entity_id.s32,
			             BRIBE_ENTITY_ID(gm_LocalPlayerSlot),
			             *(char*) &gm_ActiveTownIndex, *(int*) (msg.pkt + 0x78));
			cm_SendCopyEntityData(msg.pkt + 0x18);
			cm_SendTraceEnd((void*) ADDR_6AB168);
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) BRIBE_CALLBACK, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
