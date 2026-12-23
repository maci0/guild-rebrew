#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* Dialog message loop for 0x6ac5d8: validates the click id through
   gm_CanBuildBuildingType, shows the dialog, then forwards the 0x39 packet to
   cm_SendCopyEntityData while main_RunFrameLoop keeps the loop alive. */

#include "Develop/DieGildeAddOn/game/he_message_header.h"
int gm_CanBuildBuildingType(int, int);
int d2_ShowModalMessageBox(int, int);
void* d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(void*);
void d2_DestroyForm(void*);
int gm_CalculateGebaeudeValue(char*, int);
int gm_AmountToUnits(int, char);
int d2_SetForm(void*, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(void*, int, int);
void d2_SetElementValue(int, int, int, int);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
int gm_SearchTable67(int);
int gm_ConvertUnitsToAmount(int, char);
int d2_GetControlValue(int);
int gm_CheckEntityStock(char*, int, char);
void cm_SendCopyEntityData(void*);
void cm_RequestChangeBits(int, int, int, int, int);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#define SELL_SET_VALUES d2_SetElementValue
#define SELL_FORM 0x62ce8c
#define SELL_REJECT_SLOT 0x144013c
#elif defined(REBREW_GOLDDETL)
extern char str_Panel_Gebaeude_Verkaufen_pergament[35];
#define SELL_SET_VALUES d2_SetElementValue
#define SELL_FORM ((int) str_Panel_Gebaeude_Verkaufen_pergament)
#define SELL_REJECT_SLOT ((int) txt_TextEntries + 0x5f7c)
#else
extern char str_Panel_Gebaeude_Verkaufen_pergament[35];
#define SELL_SET_VALUES d2_SetElementValue
#define SELL_FORM ((int) str_Panel_Gebaeude_Verkaufen_pergament)
#define SELL_REJECT_SLOT ((int) txt_TextEntries + 0x5f7c)
#endif

/* ADDRESS: GOLDTL 0x005c35d0 */
/* ADDRESS: GOLD 0x005b7cd0 */
/* ADDRESS: GOLDDE 0x005b7b80 */
/* ADDRESS: GOLDDETL 0x005a5a10 */
void d2_RunSellGebaeudeDialog(BUILDING_RECORD* e)
{
	int list_text;
	char pkt[0xf8];
	int w;
	int ctl;
	int x;
	int y;
	void* dlg;
	int id;

	id = e->entity_id.s32;
	if (gm_CanBuildBuildingType(e->type.u8, gm_LocalPlayerSlot) != 1) {
		d2_ShowModalMessageBox(*(int*) SELL_REJECT_SLOT, 0);
		return;
	}
	dlg = d2_LoadForm(0, 0, (char*) SELL_FORM);
	d2_CenterDialogWindows(dlg);
	x = gm_CalculateGebaeudeValue((char*) e, e->condition_percent.s8);
	w = gm_AmountToUnits(x, gm_ActiveTownIndex);
	d2_SetForm(dlg, 2);
	list_text = io_AppendText((char*) (0x17de), e->owner_slot_index.u16, e, gm_ActiveTownIndex);
	ctl = d2_GetWindowListItem(dlg, 2, list_text);
	x = ((double) w * 10.0);
	y = ((double) w * 0.5);
	SELL_SET_VALUES(ctl, y, x, w);
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop(0, 0x677c7);
	do {
		x = gm_SearchTable67(id);
		if ((e->state_flags.u16 & 0x400) != 0 || x == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {

			if (gm_CheckEntityStock(
					(gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c),
					gm_ConvertUnitsToAmount(d2_GetControlValue(ctl), gm_ActiveTownIndex),
					gm_ActiveTownIndex
				)) {
				pkt[4] = 0x21;
				((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = *(int*) (gm_EntityIdField + e->owner_slot_index.u16 * 0x21c);
				pkt[0x36] = 9;
				((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = -1;
				pkt[0x36] = 9;
				*(int*) (pkt + 0x58) = e->entity_id.s32;
				*(int*) (pkt + 0x5c) = gm_ConvertUnitsToAmount(d2_GetControlValue(ctl), gm_ActiveTownIndex);
				*(int*) (pkt + 0x60) = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
				cm_SendCopyEntityData(pkt);
				cm_RequestChangeBits(e->entity_id.s32, 0x5a, 2, 0x200, 0);
			}
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunSellGebaeudeDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
}
