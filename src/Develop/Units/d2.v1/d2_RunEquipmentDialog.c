#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/Units/d2.v1/d2_training_rows.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"
extern Slot_778da0 d2_StockUiSlots[16];
extern Slot_778da0 d2_TradeCartUiSlots[8];
#include "Develop/DieGildeAddOn/game/client_data.h"

extern char* g_item_def_table;     /* 0x0099ec10 */
extern int g_14aba94;              /* 0x014aba94 */
extern int g_14aba98;              /* 0x014aba98 */
extern int g_14aba9c;              /* 0x014aba9c */
extern int g_14abaa0;              /* 0x014abaa0 */
extern int io_LeftButtonClicked;   /* 0x014ce8cc */
extern int io_RightButtonReleased; /* 0x014ce8e0 */
extern int d2_HoveredWindow;       /* 0x0100f894 */
extern int d2_DialogButtonAction;  /* 0x0100f1dc */
#ifndef REBREW_GOLD
extern char* d2_Controls; /* 0x01015ea0 */
#endif
extern int d2_CurrentElementId;                      /* 0x0067d370 */
extern int d2_CurrentWindowId;                       /* 0x00772514 */
extern unsigned char gm_ActiveTownIndex;             /* 0x00773d75 */
#include "Develop/Units/d2.v1/client_dialog_state.h" /* 0x00774654 */
extern int d2_TrainingRowCount;                      /* 0x00775334 */
extern int main_LoopFlags;                           /* 0x007e46ac */
extern char s_6ac7b0[];                              /* 0x006ac7b0 */

int d2_CheckOwnerBlocked(int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
int d2_ShowModalMessageBox(int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_ResetTrainingRows(int);
int d2_SetOverlayAnimation(int, int);
int d2_ResetBuildingUiSlots(void);
int d2_DrawPanelFrame(int, int, int);
int d2_GetFormWindow(int, int);
int d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int d2_SyncWareProduktionSlotGrid(int, int);
int d2_RefreshWorkshopInventoryGrids(int, int, int, int);
int d2_SyncProduktionSlotGrid(int, int);
int d2_GetControlValue(int);
WEAPON_SPEC* gm_LookupWeaponSpec(int);
int* gm_GetEquippedCombatGear(int);
int gm_CheckBuildingCategoryForItem(void*, int);
int cm_SendSellObjekt(int, int, int, int, char, int);
int d2_CreateGuiWindow(int, int, int, ...);
void cm_StepCommandQueue(void);
void d2_ClearSelectedControl(void);
int ch_UpdateHeldObjectAttachment(int);
int d2_UpdateTrainingRows(int, int);
int d2_SetLabelText(int, char*);
int d2_DestroyForm(int);
int main_RunFrameLoop(int, int);
int __itoa(int, char*, int);
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x005c72f0 */
/* ADDRESS: GOLDDE 0x005a9190 */
void d2_RunEquipmentDialog(int building_record)
{
	int record_index_or_result;
	int scroll_count_label;
	int scroll_up_control[1];
	int scroll_down_control[1];
	char training_count_text[256];
	int weapon_item_id;
	int inventory_grid_ready;
	int frame_loop_flags;
	int selected_worker_record;
	OBJECT_INSTANCE* equipment_container;
	char* item_definition;
	int* training_row_cursor;
	int dialog_id;

	record_index_or_result = building_record;
	inventory_grid_ready = 0;
	scroll_count_label = -1;
	if (d2_CheckOwnerBlocked(building_record) != 0) {
		return;
	}
	frame_loop_flags = (main_LoopFlags & 0x10000) != 0 ? 0x7d6c6 : 0x677c7;

	equipment_container = gm_QueryEntities(*(int*) (record_index_or_result + 0x5d), 2, 0, 0x2a, 6);
	if (equipment_container == 0) {
		equipment_container = gm_QueryEntities(*(int*) (record_index_or_result + 0x5d), 2, 0, 0x116, 6);
	}
	if (equipment_container == 0) {
		d2_ShowModalMessageBox(g_14aba98, 0);
		return;
	}
	dialog_id = d2_LoadForm(0, 0, s_6ac7b0);
	d2_CenterDialogWindows(dialog_id);
	d2_SetForm(dialog_id, 3);
	io_AppendText((char*) (0x19db));
	d2_ResetTrainingRows(record_index_or_result);
	d2_SetOverlayAnimation(0, 0);
	d2_ResetBuildingUiSlots();
	d2_SetForm(dialog_id, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x72f, 0);
	d2_CreateWindowScrollbar(
		0x270,
		0x15c,
		d2_CurrentWindowId,
		d2_GetFormWindow(dialog_id, 2),
		0x78,
		scroll_down_control,
		scroll_up_control,
		&scroll_count_label
	);
	((D2_CONTROL_TL*) (d2_Controls))[scroll_count_label].font = 0x54;
	item_definition = g_item_def_table + (unsigned int) equipment_container->type.u16 * 0x41;
refresh_equipment_grid:
	record_index_or_result = building_record;
	if (equipment_container->type.u16 != 0x116 && *item_definition != 0x11) {
		if (*item_definition == 0x05) {
			inventory_grid_ready = d2_SyncWareProduktionSlotGrid(building_record, (int) equipment_container);
			d2_RefreshWorkshopInventoryGrids(dialog_id, 1, 1, record_index_or_result);
		}
	}
	else {
		inventory_grid_ready = d2_SyncProduktionSlotGrid(building_record, (int) equipment_container);
		d2_DrawProduktionSlotGrid(dialog_id, 1, 1, record_index_or_result, (short*) equipment_container);
	}
	if (d2_DialogButtonAction != -1 && inventory_grid_ready != 0) {
		record_index_or_result = 0;
		training_row_cursor = (int*) ((int) d2_TrainingRows + 0x8);
		for (;;) {
			if (training_row_cursor[-2] != 0 && *training_row_cursor == d2_CurrentElementId) {
				selected_worker_record = d2_TrainingRows[record_index_or_result].entity;
				if (selected_worker_record != 0) {
					cm_BeginCommandSync();
					d2_ClearSelectedControl();
					for (record_index_or_result = 0; record_index_or_result < 16; record_index_or_result++) {
						if (d2_StockUiSlots[record_index_or_result].x10 != -1 &&
							d2_GetControlValue(d2_StockUiSlots[record_index_or_result].x10) != 0) {
							if (gm_LookupWeaponSpec(d2_StockUiSlots[record_index_or_result].x0) != 0) {
								if (*gm_GetEquippedCombatGear(selected_worker_record) != 0) {
									d2_ShowModalMessageBox(g_14aba9c, 4);
									continue;
								}
								weapon_item_id = d2_StockUiSlots[record_index_or_result].x0;
								if (gm_CheckBuildingCategoryForItem((void*) selected_worker_record, weapon_item_id) !=
									0) {
									cm_SendSellObjekt(
										*(int*) (selected_worker_record + 4),
										equipment_container->entity_id.s32,
										weapon_item_id,
										1,
										gm_ActiveTownIndex,
										0
									);
									d2_CreateGuiWindow(
										d2_StockUiSlots[record_index_or_result].x10,
										0,
										d2_StockUiSlots[record_index_or_result].x30,
										d2_GetControlValue(d2_StockUiSlots[record_index_or_result].x10) - 1,
										0
									);
									break;
								}
								d2_ShowModalMessageBox(g_14abaa0, 4);
								break;
							}
							else {
								d2_ShowModalMessageBox(g_14aba94, 0);
								break;
							}
						}
					}
					for (record_index_or_result = 0; record_index_or_result < 8; record_index_or_result++) {
						if (d2_TradeCartUiSlots[record_index_or_result].x10 != -1 &&
							d2_GetControlValue(d2_TradeCartUiSlots[record_index_or_result].x10) != 0) {
							if (gm_LookupWeaponSpec(d2_TradeCartUiSlots[record_index_or_result].x0) != 0) {
								weapon_item_id = d2_TradeCartUiSlots[record_index_or_result].x0;
								if (gm_CheckBuildingCategoryForItem((void*) selected_worker_record, weapon_item_id) !=
									0) {
									cm_SendSellObjekt(
										*(int*) (selected_worker_record + 4),
										equipment_container->entity_id.s32,
										weapon_item_id,
										1,
										gm_ActiveTownIndex,
										0
									);
									d2_CreateGuiWindow(
										d2_TradeCartUiSlots[record_index_or_result].x10,
										0,
										d2_TradeCartUiSlots[record_index_or_result].x30,
										d2_GetControlValue(d2_TradeCartUiSlots[record_index_or_result].x10) - 1,
										0
									);
									break;
								}
								d2_ShowModalMessageBox(g_14abaa0, 0);
								break;
							}
							else {
								d2_ShowModalMessageBox(g_14aba94, 0);
								break;
							}
						}
					}
					cm_EndCommandSync();
					while (cm_AreQueuedCommandsDone() == 0) {
						cm_StepCommandQueue();
					}
					ch_UpdateHeldObjectAttachment(selected_worker_record);
				}
				break;
			}
			training_row_cursor += 0x10;
			record_index_or_result += 1;
			if ((int) training_row_cursor >= (int) d2_TrainingRows + 0x808) {
				break;
			}
		}
	}
	record_index_or_result = d2_UpdateTrainingRows(dialog_id, 2);
	if (d2_HoveredWindow == d2_Forms[dialog_id].wins[1] && record_index_or_result != 0 && io_LeftButtonClicked != 0) {
		cm_BeginCommandSync();
		training_row_cursor = (int*) ((int) d2_TrainingRows + 0x0);
		do {
			if (*training_row_cursor != 0) {
				int* q;
				int n;
				q = &training_row_cursor[4];
				n = 6;
				do {
					if (*q != -1 && d2_GetControlValue(*q) != 0) {
						cm_SendSellObjekt(
							equipment_container->entity_id.s32,
							*(int*) (*training_row_cursor + 4),
							q[1],
							1,
							gm_ActiveTownIndex,
							0
						);
					}
					q += 2;
					n -= 1;
				} while (n != 0);
			}
			training_row_cursor += 0x10;
		} while ((int) training_row_cursor < ((int) d2_TrainingRows + 0x800));
		cm_EndCommandSync();
		record_index_or_result = cm_AreQueuedCommandsDone();
		while (record_index_or_result == 0) {
			cm_StepCommandQueue();
			record_index_or_result = cm_AreQueuedCommandsDone();
		}
		training_row_cursor = (int*) ((int) d2_TrainingRows + 0x0);
		do {
			if (*training_row_cursor != 0) {
				ch_UpdateHeldObjectAttachment(*training_row_cursor);
			}
			training_row_cursor += 0x10;
		} while ((int) training_row_cursor < ((int) d2_TrainingRows + 0x800));
	}
	__itoa(d2_TrainingRowCount, training_count_text, 10);
	d2_SetLabelText(scroll_count_label, training_count_text);
	if (io_RightButtonReleased != 0) {
		if (CountDisplayCounters() == 0) {
			d2_DialogCloseRequested = 1;
		}
		else {
			int* q;
			ResetDisplayCounters();
			q = (int*) ((int) d2_StockUiSlots + 0x10);
			do {
				record_index_or_result = *q;
				if (record_index_or_result != -1 && d2_GetControlValue(record_index_or_result) != 0) {
					d2_CreateGuiWindow(*q, 0, q[8], 0, 0);
				}
				q += 0xe;
			} while ((int) q < ((int) d2_StockUiSlots + 0x390));
			q = (int*) ((int) d2_TradeCartUiSlots + 0x10);
			do {
				record_index_or_result = *q;
				if (record_index_or_result != -1 && d2_GetControlValue(record_index_or_result) != 0) {
					d2_CreateGuiWindow(*q, 0, q[8], 0, 0);
				}
				q += 0xe;
			} while ((int) q < ((int) d2_TradeCartUiSlots + 0x1d0));
			training_row_cursor = (int*) ((int) d2_TrainingRows + 0x10);
			do {
				if (training_row_cursor[-4] != 0) {
					int* q2;
					int n;
					record_index_or_result = 6;
					q2 = training_row_cursor;
					do {
						if (*q2 != -1) {
							d2_CreateGuiWindow(*q2, 0, 0, 0);
						}
						q2 += 2;
						record_index_or_result -= 1;
					} while (record_index_or_result != 0);
				}
				training_row_cursor += 0x10;
			} while ((int) training_row_cursor < (int) d2_TrainingRows + 0x810);
		}
	}
	record_index_or_result = main_RunFrameLoop((int) d2_RunEquipmentDialog, frame_loop_flags);
	if (record_index_or_result != 0) {
		goto refresh_equipment_grid;
	}
	d2_DestroyForm(dialog_id);
	d3_EndCameraAndUiMode();
}
