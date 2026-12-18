#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern char* g_entity_type_table;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_InventoryPanelWindowId;
extern int gm_GameTimeHour;
extern char str_empty[];
#include "Develop/Units/d2.v1/gold_window.h"
#ifndef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[];
#endif
extern GuiObj d2_Forms[];
extern int d2_SelectedEntityUiFlags;
extern char* lpObjektePROT;
extern char* d2_SelectedBuilding;
#include "Develop/client_types.h"
extern D2_ITEM_BUTTON d2_InventoryItemButtons[6];
extern int d2_PendingTradeCartCostDelta;
extern int d2_ObjektNameTable[];
extern char* gm_MarketEntity;

OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_DispatchTutorialInput(int, int, int, int);
int d2_SetForm(int, int);
void d2_CreateButtonRow(int, int, int*, int, ...);
int d2_SetSlotVisibility(int, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
int d2_GetFormWindow(int, int, int, int*, int*, int*);
void d2_DrawPanelFrame(int, int, int);
void d2_CreateWindowScrollbar(int, int, int, int);
int io_AppendText(char*, ...);
void d2_ResetBuildingUiSlots(void);
void d2_SetOverlayAnimation(int, int);
int d2_AddElementToWindow(int, int, int, int);
void d2_OpenEntityQuickSlots(int, int, int, int, int);
int gm_IsGebaeudeOpen(int, int, int);
int gm_HasActiveSpecialObject(char*, int);
int d2_BuildProduktionSlotGrid(int, int);
int d2_LayoutProduktionSlotGrid(int, int, int, int);
int d2_SyncWareProduktionSlotGrid(char* building, char* a1);
int d2_RefreshWorkshopInventoryGrids(int, int, int, int);
int d2_SyncProduktionSlotGrid(int market_context, char* storage_panel);
int gm_IsWarehouse(int);
int gm_CanTradeWithObject(int, int);
void d2_CloseWindow(int);
int he_StartHandlungSearch(int, int, int, int, int, ...);
int d2_AddWindowValueGauge(int, ...);
int d2_CreateChildWindow(int, int, int, int, int, int);
int d2_SetElementFont(int, int);
int he_fn_Handlung(void);
int gm_NextEntityQueryMatch(void);
void d2_SetElementValue(int, ...);
void io_FormatTextBuffer(int, int, ...);
int cm_BeginPacketFieldDelta(char*, int);
int cm_AppendCommandSyncField(int, int, int, void*);
void cm_SendSetAttribute(void);
void d2_ShowStatusBanner(char* a);
int d2_SetControlText(int, int);
int d2_SetFormVisibility(int, int);
void d2_RunTradeRouteEditor(int);
int d2_GetControlValue(int);
int gm_GetStorageSlotCapacity(int, int);
int d2_AddWindowField(int, int, int, int, int);
unsigned int d2_UpdateActiveItemSlots(void);
void d2_AddDisplayCounter(int key, int amt);
int d2_CanCloseWindowDuringTutorial(void);
void d3_EndCameraAndUiMode(void);
float gm_GetSeasonPrice(int, int);
float gm_RandomFloat01(void);
int ob_TransportFromLager(
	int destination_entity_id,
	char* source_storage_record,
	char* market_building,
	int charge_for_goods,
	int destination_inventory,
	float production_bonus_factor,
	int market_index,
	int trade_flags
);
int d2_ShowModalMessageBox(int, int);
int gm_CheckInventoryCapacity(char*, int, int);
int gm_AddTime(int, int, int, int);
int gm_PackGameTime(int, int);
int cm_RequestMoveCredits(int, int, char, int);
int cm_SendSellObjekt(int, int, int, int, int, int);
int cm_RequestChrWalkToDummy(int, int, int, int);
int cm_SendCopyEntityData(int);
float eval_ObjektPreis2Credits(int, int);
int sb_PlayVoice(int, int, int, int, int, int, int);
int gm_CheckEntityStock(int, int, int);
int d2_DestroyForm(int);
int d2_SellObjectsDialog(int, int);
int cm_DispatchCartTransfer(int, int, int, int);
void cm_CompleteAction0x0f(int);
void d2_CalcTradeCartCost(int, float, int);
int gm_eval_SlotVoll(int, int, int);
int gm_ConvertUnitsToAmount(int, int);
int cm_RequestClearLagerslot(int, int);
int d2_RunCityScrollMapDialog(int, int, int, int, int);
int gm_CheckEntityType(int);
int d3snd_PlayWorkerOrderVoice(void);
void gm_CalcEntityInventoryStats(int, int*);
int main_RunFrameLoop(void*, int);

/* The 0xf0-byte entity slot retains the unknown range at +0x20. */
typedef struct {
	int entity_ptr;
	int action_ptr;
	int is_selected;
	int entity_control_id;
	int child_window_id;
	int entity_gauge_id;
	int entity_icon_id;
	int trade_route_control_id;
	char pad20[0xb8];
	int item_control_ids[3];
	int item_capacity_gauge_ids[3];
} TRADE_INVENTORY_ENTITY_SLOT;

/*
 * Trade/transport inventory panel controller, frameless __chkstk frame
 * 0x1848 with saved ebx, ebp, esi, edi; arg1 at 0x184c, arg2 at 0x1850.
 * Native extents (offsets from the frame base, i.e. the value added to esp):
 * scalars 0x00..0x158, struct 0xb4 at 0x15c, 16 entity slots of 0xf0 at
 * 0x6d8, two 0x100 objects at 0x15d8/0x16d8, int[28] at 0x17d8.
 * The frame struct below holds those extents while the 0x5af320 body
 * (3413 instructions) is reconstructed; native locals stay separate and the
 * register assignment (ebp as the zero register, esi for arg1) only
 * converges once the whole body exists.
 */
typedef struct {
	int v10;
	int v1c;
	int trade_building;
	int storage_object;
	int v20;
	int v24;
	int v28;
	int panel_form_id;
	int v30;
	int trade_town_index;
	int v38;
	int v3c;
	int v40;
	int item_filter_object;
	int has_cart_selection;
	int v4c;
	float production_bonus;
	int repair_button_id;
	int sell_button_id;
	int escort_sync_storage;
	int has_active_item_slots;
	float sale_multiplier;
	int is_building_kind_10;
	int new_cart_button_id;
	int cart_management_mode;
	int building_prototype;
	int option_control_id;
	int original_building;
	int market_stall_mode;
	float v84;
	int v88;
	float v8c;
	int previous_option_value;
	int v94;
	int v98;
	int trade_control_offset;
	int destination_button_id;
	int vA4;
	int destination_button_offset;
	int panel_form_word_offset;
	int trade_control_id;
	int form_text_control_id;
	int repair_time_start;
	int repair_time_hour;
	int repair_time_slice;
	int repair_time_tail;
	int packed_repair_time;
	int max_condition_loss;
	int current_element_id;
	int building_button_ids[7];
	int building_type_ids[7];
	int item_x_offsets[9];
	int down_button_id;
	int up_button_id;
	int destination_row_id;
	int repair_row_id;
	int new_cart_row_id;
	int sell_row_id;
	int v148;
	int v14C;
	int v150;
	int v154;
	int inventory_slot_count;
	char inventory_stats_body[0xb4];
	char dialog_workspace[0x4c8];
	TRADE_INVENTORY_ENTITY_SLOT entity_slots[16];
	char first_status_buffer[0x100];
	char second_status_buffer[0x100];
	char selected_entity_list[0x80];
} TRADE_PANEL_FRAME;

/* ADDRESS: GOLD 0x005af320 */
int d2_RunTradeTransportPanel(int entity, int flags)
{
	TRADE_PANEL_FRAME f;
	int idx;
	int i;
	int j;
	OBJECT_INSTANCE* h;
	int slot_value;
	TRADE_INVENTORY_ENTITY_SLOT* e;

	f.inventory_slot_count = 0;
	memset(f.inventory_stats_body, 0, 0xb4);
	f.storage_object = 0;
	f.item_filter_object = 0;
	f.v94 = 0;
	f.original_building = entity;
	f.v88 = 0;
	f.item_x_offsets[0] = 0x51;
	f.item_x_offsets[1] = 0;
	f.item_x_offsets[2] = 0;
	f.item_x_offsets[3] = 0x30;
	f.item_x_offsets[4] = 0x71;
	f.item_x_offsets[5] = 0;
	f.item_x_offsets[6] = 0x11;
	f.item_x_offsets[7] = 0x52;
	f.item_x_offsets[8] = 0x93;
	f.v38 = 0;
	f.is_building_kind_10 = 0;
	f.v40 = 0;
	f.v3c = 0;
	f.v4c = 0;
	f.has_active_item_slots = 0;
	f.production_bonus = 1.0f;
	f.previous_option_value = -1;
	f.building_button_ids[0] = -1;
	f.building_button_ids[1] = -1;
	f.building_button_ids[2] = -1;
	f.building_button_ids[3] = -1;
	f.building_button_ids[4] = -1;
	f.building_button_ids[5] = -1;
	f.building_button_ids[6] = -1;
	f.building_type_ids[0] = 0x95;
	f.building_type_ids[1] = 0x92;
	f.building_type_ids[2] = 0x93;
	f.building_type_ids[3] = 0x94;
	f.building_type_ids[4] = 0x97;
	f.building_type_ids[5] = 0x96;
	f.building_type_ids[6] = 0x2db;
	f.vA4 = -1;
	f.trade_building = entity;
	f.market_stall_mode = flags & 8;

	if (f.market_stall_mode != 0) {
		int* tp;

		f.vA4 = d2_LoadForm((short) (d2_ViewportWidth - 0x68), 0x106, "panel\\infopanel_marktstand");
		tp = (int*) 0x143a588;
		for (i = 0; i < 7; i++) {
			int d;

			d = f.building_button_ids[i] = d2_CreateWindowTextButton(0, 0xc + i * 0x18, *tp);
			tp = tp + 1;
			if (*(unsigned short*) (int) sv_SelectedBuilding == f.building_type_ids[i]) {
				int k;
				k = d * 0x2ec;
				*(int*) ((int) d2_Controls + k + 0x28) = 1;
				*(int*) ((int) d2_Controls + k + 0x2c) = 1;
			}
		}
		f.trade_building = *(int*) &gm_MarketEntity;
	}

	/* 0x5bab17: table-row pointer for the first selected entity */
	{
		extern char cm_LastCartEscortCount;
		cm_LastCartEscortCount = 0;
	}
	idx = *(unsigned char*) entity;
	f.building_prototype = (int) g_entity_type_table + idx + idx * 0x24c;

	if ((int) sv_SelectedBuilding != 0) {
		f.cart_management_mode = flags & 1;
		if (f.cart_management_mode != 0) {
			/* 0x5bab5a: refresh slot 0xff, then the 0x2a and 0x116 rows */
			f.item_filter_object = (int) gm_QueryEntities(*(int*) ((int) sv_SelectedBuilding + 0x14), 2, 0, 0xff, 6);
			f.storage_object = (int) gm_QueryEntities(*(int*) ((int) sv_SelectedBuilding + 0x14), 2, 4, 5, 6);
			if (f.storage_object == 0) {
				f.storage_object = (int) gm_QueryEntities(*(int*) ((int) sv_SelectedBuilding + 0x14), 1, 4, 0x11);
			}
			if (f.storage_object == 0) {
				f.storage_object = (int) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 0, 0x2a, 6);
			}
			if (f.storage_object == 0) {
				f.storage_object = (int) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 0, 0x116, 6);
			}
			if (f.storage_object != 0) {
				goto l_packet;
			}
		}
		else {
			/* 0x5babe5: the a2 == 2 / a2 == 4 rows, nothing otherwise */
			if (flags == 2) {
				f.storage_object =
					(int) gm_QueryEntities(*(int*) ((int) sv_SelectedBuilding + 0x14), flags, 0, 0x1db, 6);
			}
			else if (flags == 4) {
				f.storage_object = (int) gm_QueryEntities(*(int*) ((int) sv_SelectedBuilding + 0x14), 2, 0, 0x1dc, 6);
			}
			else {
				goto l_after;
			}
			if (f.storage_object != 0) {
				goto l_packet;
			}
			goto l_after;
		}
	}
	else {
		f.cart_management_mode = flags & 1;
		if (f.cart_management_mode == 0) {
			if (flags == 2) {
				f.storage_object = (int) gm_QueryEntities(*(int*) (entity + 0x5d), flags, 0, 0x1db, 6);
			}
			else if (flags == 4) {
				f.storage_object = (int) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 0, 0x1dc, 6);
			}
			else {
				goto l_after;
			}
			if (f.storage_object != 0) {
				goto l_packet;
			}
			goto l_after;
		}
		else {
			/* 0x5bac1b: entity slot rows without an open container */
			f.storage_object = (int) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 0, 0x2a, 6);
			if (f.storage_object != 0) {
				goto l_packet;
			}
			f.storage_object = (int) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 0, 0x116, 6);
			if (f.storage_object != 0) {
				goto l_packet;
			}
			goto l_after;
		}
	}

l_packet:
	/* 0x5bac7d: the packet header word indexes the 0x41-byte record table */
	{
		int pk;

		pk = *(unsigned short*) (char*) f.storage_object;
		f.v94 = (int) lpObjektePROT + (pk << 6) + pk;
	}

l_after:
	/* 0x5bac98: clear the 16 entity slots */
	e = f.entity_slots;
	for (i = 0; i < 16; i++) {
		e->entity_control_id = -1;
		e->child_window_id = -1;
		e->entity_gauge_id = -1;
		e->entity_icon_id = -1;
		e->entity_ptr = 0;
		e->action_ptr = 0;
		e->is_selected = 0;
		for (j = 0; j < 3; j++) {
			e->item_control_ids[j] = -1;
			e->item_capacity_gauge_ids[j] = -1;
		}
		e++;
	}

	/* 0x5bacd6: open the panel window and select its fourth page */
	d2_DispatchTutorialInput(0x23, entity, 0, 0);
	f.panel_form_id = d2_LoadForm(0, 0, "Handel\\Handel_Transport");
	d2_CenterDialogWindows(f.panel_form_id);
	d2_SetForm(f.panel_form_id, 4);

	if (f.cart_management_mode != 0) {
		/* 0x5bad0e: four row ids through the shared layout helper */
		d2_CreateButtonRow(
			d2_CurrentWindowId,
			0,
			&f.destination_row_id,
			4,
			*(int*) 0x143a50c,
			*(int*) 0x143a508,
			*(int*) 0x143a504,
			*(int*) 0x143a510
		);
		f.new_cart_button_id = f.new_cart_row_id;
		f.sell_button_id = f.sell_row_id;
		f.trade_town_index = gm_ActiveTownIndex;
		f.repair_button_id = f.repair_row_id;
	}
	else {
		/* 0x5bad6d: one row id, then the entity's own selection field */
		d2_CreateButtonRow(d2_CurrentWindowId, 0, &f.destination_row_id, 1, *(int*) 0x143a50c);
		f.new_cart_button_id = -1;
		f.sell_button_id = -1;
		f.trade_town_index = *(int*) (f.trade_building + 0x65);
		f.repair_button_id = -1;
	}

	/* 0x5bada3: page zero, then the transport-entity branch */
	f.destination_button_id = f.destination_row_id;
	d2_SetForm(f.panel_form_id, 0);

	if (flags == 2) {
		f.v40 = 1;
		f.production_bonus = gm_CalcLevelProductionBonus(gm_LocalPlayerSlot);
	}
	else if (flags == 4) {
		f.v3c = 1;
		f.production_bonus = gm_CalcLevelProductionBonus(gm_LocalPlayerSlot);
	}
	else if (*(short*) (f.trade_building + 0x27) == (short) gm_LocalPlayerSlot) {
		f.v4c = 1;
	}
	else {
		if (*(char*) f.building_prototype == 0xa) {
			f.sell_button_id = 1;
			/* 0x5bae4e: the search result lands in the v88 slot, not a1 */
			f.v88 = (int) gm_StartFilteredEntitySearch(1, 0, 0x44);
			f.v40 = 1;
			f.production_bonus = gm_CalcLevelProductionBonus(gm_LocalPlayerSlot);
		}
		f.v3c = 1;
		if (f.repair_button_id != -1) {
			d2_SetSlotVisibility(f.repair_button_id, 0);
		}
		if (f.new_cart_button_id != -1) {
			d2_SetSlotVisibility(f.new_cart_button_id, 0);
		}
		if (f.sell_button_id != -1) {
			d2_SetSlotVisibility(f.sell_button_id, 0);
		}
	}

	d2_SetForm(f.panel_form_id, 0);

	/* 0x5baec2: status-line message id for the current container state */
	if (d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0) {
		d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x73f);
	}
	else {
		int msg;
		unsigned char kind;

		kind = *(unsigned char*) f.building_prototype;
		msg = 0x70b;
		if (kind == 0x13 || kind == 4 || kind == 0x10) {
			msg = 0x72f;
		}
		else if (kind == 8 || kind == 0xe) {
			msg = 0x70f;
		}
		else if (kind == 6) {
			msg = 0x713;
		}
		else if (kind == 0x16) {
			msg = 0x717;
		}
		else if (kind == 0xd || kind == 0xc || kind == 0xb) {
			msg = 0x71b;
		}
		else if (kind == 2 || kind == 7) {
			msg = 0x737;
		}
		/* the native arms push 0x73f when the trade flag is set */
		if (f.v3c == 0) {
			d2_DrawPanelFrame(d2_CurrentWindowId, msg, 0x741);
		}
		else {
			d2_DrawPanelFrame(d2_CurrentWindowId, msg, 0x73f);
		}
	}

	/* 0x5baf75: the item rectangle and its definition-table entry */
	d2_CreateWindowScrollbar(
		0x270,
		0x15c,
		d2_CurrentWindowId,
		d2_GetFormWindow(f.panel_form_id, 2, 0x5e2, &f.down_button_id, &f.up_button_id, &f.form_text_control_id)
	);
	d2_Controls[f.form_text_control_id].font = 0x54;
	d2_SetForm(f.panel_form_id, 3);

	if (flags == 2) {
		io_AppendText((char*) (0xd0), gm_TownTable + *(int*) (f.trade_building + 0x65) * 0x2f4);
	}
	else if (flags == 4) {
		io_AppendText((char*) (0xcf), gm_TownTable + *(int*) (f.trade_building + 0x65) * 0x2f4);
	}
	else if ((int) sv_SelectedBuilding != 0 && d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0) {
		io_AppendText((char*) (0x9a8 + *(unsigned short*) ((int) sv_SelectedBuilding) * 2));
	}
	else {
		io_AppendText((char*) (f.v3c != 0 ? 0xcd : 0xcc));
	}

	d2_SetForm(f.panel_form_id, 2);
	d2_ResetBuildingUiSlots();
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(f.panel_form_id, 0);

	/* 0x5bb0ab: the two scroll-bar rows and the item table entry */
	d2_OpenEntityQuickSlots(d2_CurrentWindowId, 0x172, 0x64, gm_LocalPlayerSlot, 0x1f3c);
	d2_SetForm(f.panel_form_id, 0);
	f.option_control_id = d2_AddElementToWindow(0x261, 0xd2, 0x528, d2_CurrentWindowId);
	{
		int k;
		k = f.option_control_id * 0x2ec;
		*(int*) ((int) d2_Controls + k + 0x1c0) = 3;
		*(int*) ((int) d2_Controls + k + 0x48) = 1;
	}
	f.trade_control_id = d2_AddElementToWindow(0x261, 0x104, 0x527, d2_CurrentWindowId);
	f.trade_control_offset = f.trade_control_id * 0x2ec;
	*(int*) ((int) d2_Controls + f.trade_control_offset + 0x1c0) = 3;
	d2_ResetUiInputAndBounds();
	f.destination_button_offset = f.destination_button_id * 0x2ec;
	f.panel_form_word_offset = f.panel_form_id * 0xab;

l_5bb193:
	/* 0x5bb193: entity gate, then the trade-row lookup for the status code */
	{
		int ent;

		ent = f.trade_building;
		if ((d2_SelectedEntityUiFlags & 0x200) == 0) {
			if (gm_IsGebaeudeOpen(ent, 0, 0) == 0) {
				if ((short) gm_LocalPlayerSlot == *(short*) (ent + 0x27)) {
					goto l_c4;
				}
				f.v40 = 0;
				f.v3c = 0;
				f.v4c = 0;
				goto l_row;
			}
		}
		if (*(short*) (ent + 0x27) == (short) gm_LocalPlayerSlot) {
			goto l_c4;
		}
		if (*(char*) f.building_prototype == 0xa) {
			f.is_building_kind_10 = 1;
			f.v40 = 1;
		}
		f.v3c = 1;
	}
l_row:
	if (gm_HasActiveSpecialObject(gm_EntitySlotTable + (int) (gm_LocalPlayerSlot) * 0x21c, 0x299) != 0) {
		f.v3c = 1;
	}
	goto l_sel;
l_c4:
	f.v4c = 1;
l_sel:
	/* 0x5bb232: push the matching selection row into slot v88 */
	if (f.market_stall_mode != 0 && d2_DialogButtonAction != -1) {
		for (i = 0; i < 7; i++) {
			if (d2_CurrentElementId == f.building_button_ids[i]) {
				f.v88 = (int) gm_QueryEntities(0, 2, 7, 0, f.building_type_ids[i]);
				d2_DialogCloseRequested = 1;
			}
		}
	}

	/* 0x5bb287: hand the selected packet to the matching dialog module */
	if (*(char*) f.building_prototype == 0xa) {
		if (f.storage_object != 0) {
			f.v38 = d2_BuildProduktionSlotGrid(f.storage_object, f.item_filter_object);
			d2_LayoutProduktionSlotGrid(f.panel_form_id, 1, 1, f.trade_building);
		}
	}
	else if (f.storage_object != 0) {
		if (*(char*) f.v94 == 5) {
			f.v38 = d2_SyncWareProduktionSlotGrid(f.trade_building, f.storage_object);
			d2_RefreshWorkshopInventoryGrids(f.panel_form_id, 1, 1, f.trade_building);
		}
		else if (*(char*) f.v94 == 0x11) {
			f.v38 = d2_SyncProduktionSlotGrid(f.trade_building, f.storage_object);
			d2_DrawProduktionSlotGrid(f.panel_form_id, 1, 1, f.trade_building, (short*) f.storage_object);
		}
	}

	/* 0x5bb30b: release every entity slot and the handles it owns */
	e = f.entity_slots;
	f.v10 = 0x10;
	do {
		idx = e->entity_ptr;
		if (idx != 0) {
			if (gm_QueryEntities(
					*(int*) (f.original_building + 0x5d),
					2,
					1,
					*(int*) (idx + 2),
					3,
					(int) (gm_LocalPlayerSlot)
				) != 0 &&
				e->action_ptr == 0) {
				if (gm_IsWarehouse(f.trade_building) == 0) {
					goto l_next;
				}
				if (gm_CanTradeWithObject(f.trade_building, idx) != 0) {
					goto l_next;
				}
			}
			if (e->entity_control_id != -1) {
				e->entity_ptr = 0;
				d2_DestroyGuiElement(e->entity_control_id);
				e->entity_control_id = -1;
				e->action_ptr = 0;
			}
			j = 3;
			idx = (int) e->item_control_ids;
			do {
				if (*(int*) idx != -1) {
					d2_DestroyGuiElement(*(int*) idx);
					d2_RemoveElement(*(int*) (idx + 0xc));
					*(int*) idx = -1;
					*(int*) (idx + 0xc) = -1;
				}
				idx += 4;
			} while (--j != 0);
			d2_RemoveElement(e->entity_gauge_id);
			d2_DestroyGuiElement(e->entity_icon_id);
			d2_DestroyGuiElement(e->trade_route_control_id);
			e->entity_gauge_id = -1;
			e->entity_icon_id = -1;
			e->trade_route_control_id = -1;
			if (e->child_window_id != -1) {
				d2_CloseWindow(e->child_window_id);
				e->child_window_id = -1;
			}
		}
	l_next:
		e++;
	} while (--f.v10 != 0);

	/* 0x5bb419: fill the visible slot table from the trade container */
	f.v20 = (int) gm_QueryEntities(*(int*) (f.original_building + 0x5d), 2, 4, 0x1d, 3, (int) (gm_LocalPlayerSlot));
	for (f.v30 = 0;;) {
		if (f.v20 == 0) {
			break;
		}
		d2_SetForm(f.panel_form_id, 2);
		if (gm_IsWarehouse(entity) != 0) {
			if (gm_CanTradeWithObject(entity, f.v20) == 0) {
				goto l_fill_next;
			}
		}
		/* an entity that already owns a slot is left where it is */
		for (i = 0; i < 16; i++) {
			if (f.entity_slots[i].entity_ptr != 0 &&
				*(int*) (f.entity_slots[i].entity_ptr + 2) == *(int*) (f.v20 + 2)) {
				break;
			}
		}
		if (i < 16) {
			goto l_fill_next;
		}
		for (i = 0; i < 16; i++) {
			if (f.entity_slots[i].entity_ptr == 0) {
				break;
			}
		}
		if (i >= 16) {
			goto l_fill_next;
		}
		if (he_StartHandlungSearch(3, 0, 0xf, 2, (gm_LocalPlayerSlot), 3, *(int*) (f.v20 + 2)) != 0) {
			goto l_fill_next;
		}
		j = i * ((int) (*(short*) (d2_FileObjTable + 0x1ee7a)) + 0x16);
		e = f.entity_slots + i;
		e->entity_ptr = f.v20;
		e->entity_control_id =
			d2_AddElementToWindow(0x10, j + 0x16, 0x4ae + (int) (*(unsigned short*) f.v20), d2_CurrentWindowId);
		f.v1c = j + 0x54;
		e->entity_icon_id = d2_AddElementToWindow(0x18, f.v1c, 0x5e8, d2_CurrentWindowId);
		e->trade_route_control_id = d2_AddElementToWindow(0xac, f.v1c, 0x5eb, d2_CurrentWindowId);
		f.v1c = e->entity_control_id;
		{
			int k;
			char* src;
			char* dst;

			k = e->entity_icon_id * 0x2ec;
			*(int*) ((int) d2_Controls + k + 0x4c) = 1;
			*(int*) ((int) d2_Controls + k + 0x1c0) = 0x43;
			*(char*) ((int) d2_Controls + k + 0xbc) = str_empty[0];
			k = e->trade_route_control_id * 0x2ec;
			*(int*) ((int) d2_Controls + k + 0x4c) = 1;
			*(int*) ((int) d2_Controls + k + 0x1c0) = 0x43;
			src = *(char**) 0x144ad24;
			dst = (char*) ((int) d2_Controls + k + 0xbc);
			while ((*dst++ = *src++) != 0) {
				;
			}
		}
		d2_SetElementFont(e->trade_route_control_id, 0x54);
		e->entity_gauge_id = d2_AddWindowValueGauge(0x4b, j + 0x59, 0x50, 0, 0x64, 0x65, 0x2a, d2_CurrentWindowId);
		j += 0x26;
		e->child_window_id = d2_CreateChildWindow(0x10, j, 0xc8, 0x40, 0x10, d2_CurrentWindowId);
		d2_SetElementFont(d2_Windows[e->child_window_id].id, 0x53);
		d2_Controls[f.v1c].f4c = 1;
		i = he_StartHandlungSearch(2, 3, *(int*) (f.v20 + 2), 0, 0x11);
		while (i != 0) {
			*(int*) (i + 0x52) = gm_CurrentYear;
			*(int*) (i + 0x56) = gm_GameTimeHour;
			*(int*) (i + 0x5a) = gm_GameTimeSliceDword;
			*(short*) (i + 0x5e) = gm_GameTimeTailWord;
			*(int*) (i + 0x70) = -1;
			i = he_fn_Handlung();
		}
	l_fill_next:
		f.v20 = gm_NextEntityQueryMatch();
		if (++f.v30 >= 0x10) {
			break;
		}
	}

	/* 0x5bb720: rebind each slot to the row the container returned for it */
	for (e = f.entity_slots; e < f.entity_slots + 16; e++) {
		e->action_ptr = 0;
	}
	i = he_StartHandlungSearch(2, 0, 0xf, 2, (gm_LocalPlayerSlot));
	if (i != 0) {
		do {
			for (j = 0; j < 16; j++) {
				if (f.entity_slots[j].entity_ptr != 0 &&
					*(int*) (f.entity_slots[j].entity_ptr + 2) == *(int*) (i + 0xac)) {
					f.entity_slots[j].action_ptr = i;
				}
			}
			i = he_fn_Handlung();
		} while (i != 0);
	}
	f.has_cart_selection = 0;
	f.v30 = 0;
	f.v10 = 0;
	f.v28 = 0;

	do {
	l_slot:
		/* 0x5bb798: per-slot panel refresh, f.v28 is the slot byte offset */
		e = (TRADE_INVENTORY_ENTITY_SLOT*) ((char*) f.entity_slots + f.v28);
		if (e->entity_ptr != -1) {
			d2_CurrentWindowId = e->entity_ptr;
			io_AppendText((char*) ((int) str_dollar_C));
		}
		idx = e->entity_ptr;
		if (idx == 0) {
			goto l_da9;
		}
		gm_CalcEntityInventoryStats(idx, &f.inventory_slot_count);
		if (f.inventory_slot_count > 0) {
			j = 0;
			do {
				if (*(int*) ((char*) e + 0xd8 + j * 4) != -1) {
					d2_Controls[*(int*) ((char*) e + 0xd8 + j * 4)].hidden = (f.v38 != 0) ? 1 : 0;
				}
				j++;
			} while (j < f.inventory_slot_count);
		}
		if ((*(char*) (idx + 0x13) & 0x20) != 0) {
			io_AppendText((char*) (0xde), "$Z%s");
		}
		if (e->entity_gauge_id != -1) {
			d2_SetElementValue(e->entity_gauge_id, 0, 0x64, (int) (*(unsigned char*) (idx + 0x12)));
		}
		if (e->entity_icon_id == -1) {
			goto l_slot_handles;
		}
		i = (int) (*(signed char*) (idx + 0x28)) + 0x5e8;
		if (d2_Controls[e->entity_icon_id].f08 != i) {
			d2_SetElementImage(e->entity_icon_id, i);
		}
		j = gm_CalcEscortCost(*(int*) (f.inventory_stats_body + 0xac), (*(signed char*) (idx + 0x28)));
		io_FormatTextBuffer(
			(int) (d2_Controls[e->entity_icon_id].u.text + 0x3c),
			(int) (*(signed char*) (idx + 0x28)) + 0xe4,
			j
		);
		if (d2_DialogButtonAction == -1) {
			goto l_slot_handles;
		}
		if (d2_CurrentElementId != e->entity_icon_id) {
			goto l_slot_handles;
		}
		if (!((*(char*) (idx + 0x20) & 1) != 0)) {
			*(signed char*) (idx + 0x28) = (((int) (*(signed char*) (idx + 0x28)) + 1) % 3);
			((char*) &f.escort_sync_storage)[3] = *(signed char*) (idx + 0x28);
			cm_BeginPacketFieldDelta((char*) idx, *(int*) (idx + 2));
			cm_AppendCommandSyncField(1, 1, 0x28, (((char*) &f.escort_sync_storage) + 3));
			cm_SendSetAttribute();
		}
		else {
			d2_ShowStatusBanner(*(char**) 0x143a580);
		}
	l_slot_handles:
		/* 0x5bb937: item handle, selection frame and the list of owned rows */
		if (e->trade_route_control_id != -1) {
			d2_SetControlText(
				e->trade_route_control_id,
				(*(char*) (idx + 0x33) != 0) ? *(int*) 0x144ad6c : *(int*) 0x144ad68
			);
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == e->trade_route_control_id &&
			(*(char*) (idx + 0x20) & 1) == 0) {
			d2_SetFormVisibility(f.panel_form_id, 0);
			d2_RunTradeRouteEditor(idx);
			d2_SetFormVisibility(f.panel_form_id, 1);
		}
		{
			int k;
			if ((*(char*) (idx + 0x13) & 0x20) != 0 || (*(char*) (idx + 0x20) & 1) != 0) {
				e->is_selected = 0;
				k = e->entity_control_id * 0x2ec;
				*(int*) ((int) d2_Controls + k + 0x50) = 1;
			}
			else {
				k = e->entity_control_id * 0x2ec;
				*(int*) ((int) d2_Controls + k + 0x50) = 0;
			}
			*(int*) ((int) d2_Controls + k + 0x2c) = (e->is_selected != 0) ? 1 : 0;
		}
		gm_CalcEntityInventoryStats(idx, &f.inventory_slot_count);
		d2_SetForm(f.panel_form_id, 2);
		for (f.v20 = 0; f.v20 < f.inventory_slot_count; f.v20++) {
			for (j = 0; j < *(int*) &f.inventory_stats_body; j++) {
				if (*(int*) ((char*) e + 0xd8 + f.v20 * 4) != -1 &&
					*(short*) (f.inventory_stats_body + 0x44 + j * 2) != 0 &&
					d2_Controls[*(int*) ((char*) e + 0xd8 + f.v20 * 4)].f08 ==
						(int) (*(unsigned short*) (f.inventory_stats_body + 0x44 + j * 2)) + 0xdf) {
					break;
				}
			}
			if (j >= *(int*) &f.inventory_stats_body) {
				if (*(int*) ((char*) e + 0xd8 + f.v20 * 4) != -1) {
					d2_DestroyGuiElement(*(int*) ((char*) e + 0xd8 + f.v20 * 4));
					if (*(int*) ((char*) e + 0xe4 + f.v20 * 4) != -1) {
						d2_RemoveElement(*(int*) ((char*) e + 0xe4 + f.v20 * 4));
					}
					*(int*) ((char*) e + 0xd8 + f.v20 * 4) = -1;
					*(int*) ((char*) e + 0xe4 + f.v20 * 4) = -1;
				}
			}
		}
		/* 0x5bbaed: draw the row list of this slot */
		if (*(int*) &f.inventory_stats_body > 0) {
			for (f.v24 = 0; f.v24 < *(int*) &f.inventory_stats_body; f.v24++) {
				if (*(short*) (f.inventory_stats_body + 0x44 + f.v24 * 2) == 0) {
					continue;
				}
				for (j = 0; j < f.inventory_slot_count; j++) {
					if (*(int*) ((char*) e + 0xd8 + j * 4) != -1 &&
						d2_Controls[*(int*) ((char*) e + 0xd8 + j * 4)].f08 ==
							(int) (*(unsigned short*) (f.inventory_stats_body + 0x44 + f.v24 * 2)) + 0xdf) {
						break;
					}
				}
				if (j < f.inventory_slot_count) {
					i = ((int*) ((char*) f.entity_slots + 0xd8))[f.v10 + f.v20];
					f.v1c = ((int*) (f.inventory_stats_body + 4))[f.v24];
					j = d2_GetControlValue(i);
					if (j > 0) {
						f.has_cart_selection = 1;
					}
					d2_SetElementValue(i, 0, ((int*) (f.inventory_stats_body + 0x64))[f.v24], j);
					d2_SetElementValue(
						((int*) ((char*) f.entity_slots + 0xe4))[f.v10 + f.v20],
						0,
						f.v1c,
						((int*) (f.inventory_stats_body + 0x64))[f.v24] - j
					);
					{
						int k;
						k = i * 0x2ec;
						*(int*) ((int) d2_Controls + k + 0x1c0) = 0x22;
						*(int*) ((int) d2_Controls + k + 0x1cc) = -1;
						*(int*) ((int) d2_Controls + k + 0x1d0) = 0;
						*(int*) ((int) d2_Controls + k + 0x5c) = 1;
					}
					sprintf(
						d2_Controls[i].u.text + 0x3c,
						"%s~ %li %s",
						d2_ObjektNameTable[(int) (*(unsigned short*) (f.inventory_stats_body + 0x44 + f.v24 * 2)) * 2],
						((int*) (f.inventory_stats_body + 0x64))[f.v24],
						*(int*) 0x144a160
					);
				}
				if (f.v20 < f.inventory_slot_count) {
					continue;
				}
				for (i = 0; i < f.inventory_slot_count; i++) {
					if (*(int*) ((char*) e + 0xd8 + i * 4) == -1) {
						f.v30 = gm_GetStorageSlotCapacity(
							*(int*) (f.inventory_stats_body + 0xb0),
							(*(unsigned short*) (f.inventory_stats_body + 0x44 + f.v24 * 2))
						);
						j = (&f.item_x_offsets[0])[3 * ((int) (*(short*) e->entity_ptr) - 0x134) + i];
						j -= d2_Windows[d2_CurrentWindowId].x;
						j += d2_Controls[e->entity_control_id].x;
						f.v1c = ((int) (*(short*) (d2_FileObjTable + 0x1ee7a)) + 0x16) * f.v30 + 0x1e;
						e->item_capacity_gauge_ids[f.v10 + i] =
							d2_AddWindowValueGauge(j - 8, f.v1c - 5, 0x2f, 0, f.v30, 0x6a, 0x2d, d2_CurrentWindowId);
						{
							int d;
							d = d2_AddWindowField(
								j,
								f.v1c,
								(int) (*(unsigned short*) (f.inventory_stats_body + 0x44 + f.v24 * 2)) + 0xdf,
								0x8a,
								d2_CurrentWindowId
							);
							e->item_control_ids[f.v10 + i] = d;
							d2_SetElementFont(d, 0x54);
						}
						break;
					}
				}
			}
		}
	l_da9:
		f.v28 += 0xf0;
		f.v30++;
		f.v10 += 0x3c;
	} while (f.v28 < 0xf00);

	/* 0x5bbdd5: keep the row selection cursor in sync with the open container */
	if (d2_InventoryPanelWindowId != -1) {
		if (f.v38 == 0) {
			f.has_active_item_slots = d2_UpdateActiveItemSlots();
			i = d2_GetControlValue(f.option_control_id);
			if (f.previous_option_value != i) {
				if (i != 0) {
					d2_SetSlotVisibility(d2_Windows[d2_InventoryPanelWindowId].id, 1);
					d2_SetForm(f.panel_form_id, 2);
					d2_SetSlotVisibility(d2_Windows[d2_CurrentWindowId].id, 0);
				}
				else {
					d2_SetSlotVisibility(d2_Windows[d2_InventoryPanelWindowId].id, 0);
					d2_SetForm(f.panel_form_id, 2);
					d2_SetSlotVisibility(d2_Windows[d2_CurrentWindowId].id, 1);
				}
			}
			f.previous_option_value = i;
		}
		else {
			d2_UpdateActiveItemSlots();
		}
	}
	/* 0x5bbeb7: mark the open container row in the item table */
	i = 0;
	j = 0;
	for (e = f.entity_slots; e < f.entity_slots + 16; e++) {
		if (e->entity_ptr == 0 || e->is_selected == 0) {
			continue;
		}
		if (*(unsigned char*) (e->entity_ptr + 0x12) < 0x64) {
			j = 1;
		}
		i++;
	}
	if (i != 0) {
		{
			int k;
			k = f.destination_button_offset;
			*(int*) ((int) d2_Controls + k + 0x3c) = 0;
			*(int*) ((int) d2_Controls + k + 0x50) = 0;
		}
		if (f.sell_button_id != -1) {
			int k;
			k = f.sell_button_id * 0x2ec;
			*(int*) ((int) d2_Controls + k + 0x3c) = 0;
			*(int*) ((int) d2_Controls + k + 0x50) = 0;
		}
		if (f.cart_management_mode != 0) {
			/* the native body also stores through a -1 row here */
			if (j != 0 && f.repair_button_id != -1) {
				int k;
				k = f.repair_button_id * 0x2ec;
				*(int*) ((int) d2_Controls + k + 0x3c) = 0;
				*(int*) ((int) d2_Controls + k + 0x50) = 0;
			}
			else {
				int k;
				k = f.repair_button_id * 0x2ec;
				*(int*) ((int) d2_Controls + k + 0x3c) = 1;
				*(int*) ((int) d2_Controls + k + 0x50) = 1;
			}
		}
	}
	else {
		{
			int k;
			k = f.destination_button_offset;
			*(int*) ((int) d2_Controls + k + 0x3c) = 1;
			*(int*) ((int) d2_Controls + k + 0x50) = 1;
		}
		if (f.cart_management_mode != 0) {
			if (f.sell_button_id != -1) {
				int k;
				k = f.sell_button_id * 0x2ec;
				*(int*) ((int) d2_Controls + k + 0x3c) = 1;
				*(int*) ((int) d2_Controls + k + 0x50) = 1;
			}
			if (f.repair_button_id != -1) {
				int k;
				k = f.repair_button_id * 0x2ec;
				*(int*) ((int) d2_Controls + k + 0x3c) = 1;
				*(int*) ((int) d2_Controls + k + 0x50) = 1;
			}
		}
	}
	if (f.v38 == 0 && f.has_active_item_slots == 0) {
		ResetDisplayCounters();
	}
	if (f.has_cart_selection != 0) {
		/* 0x5bbff0: refresh the three owned-row handles of every filled slot */
		i = 0x10;
		for (e = f.entity_slots; i != 0; i--, e++) {
			if (e->entity_ptr == 0) {
				continue;
			}
			j = 3;
			idx = (int) e->item_control_ids;
			do {
				if (*(int*) idx != -1) {
					((int (*)(int, int))
						 d2_AddDisplayCounter)(d2_Controls[*(int*) idx].f08, d2_GetControlValue(*(int*) idx));
				}
				idx += 4;
			} while (--j != 0);
		}
	}

	/* 0x5bc052: tear the display counters down before the panel reloads */
	if (io_RightButtonReleased != 0) {
		if (CountDisplayCounters() != 0) {
			d2_ClearSelectedControl();
			for (e = f.entity_slots; e < f.entity_slots + 16; e++) {
				if (e->entity_ptr != 0) {
					for (j = 0; j < 3; j++) {
						if (e->item_control_ids[j] != -1) {
							d2_SetElementValue(e->item_control_ids[j], 0, 0, 0);
						}
					}
				}
			}
			for (idx = 0x6f58b0; idx < 0x6f5a70; idx += 0x38) {
				if (*(int*) idx != -1) {
					d2_SetElementValue(*(int*) idx, 0, 0, 0);
				}
			}
			for (idx = 0x6f4f70; idx < 0x6f52f0; idx += 0x38) {
				if (*(int*) idx != -1) {
					d2_SetElementValue(*(int*) idx, 0, 0, 0);
				}
			}
			for (idx = (int) d2_InventoryItemButtons; idx < (int) ((char*) d2_InventoryItemButtons + 48); idx += 8) {
				if (*(int*) (idx + 4) != 0) {
					d2_SetElementValue(*(int*) idx, 0, 0, 0);
				}
			}
			f.has_cart_selection = 0;
			f.v38 = 0;
			f.has_active_item_slots = 0;
			ResetDisplayCounters();
		}
		else {
			/* 0x5bc131: the panel's own row, or the pending dialog refresh */
			i = f.option_control_id;
			if (d2_GetControlValue(i) != 0) {
				d2_SetElementValue(i, 0);
				f.previous_option_value = 0;
			}
			else if (d2_CanCloseWindowDuringTutorial() == 1) {
				d2_DialogCloseRequested = 1;
				if (f.v88 == 0 && d2_SelectedBuilding == 0) {
					d3_EndCameraAndUiMode();
				}
			}
		}
	}

	/* 0x5bc182: the selected container row drives one slot of the panel */
	if (d2_DialogButtonAction == -1 || f.has_cart_selection != 0) {
		goto l_5bc453;
	}
	if (f.v38 == 0) {
		goto l_5bc3fa;
	}
	/* 0x5bc1a9: locate the slot bound to the current row id */
	e = f.entity_slots;
	for (j = 0; j < 16; j++, e++) {
		if (e->entity_ptr != 0 && e->entity_control_id == d2_CurrentElementId) {
			goto l_5bc2f8;
		}
	}
	goto l_5bc1d3;
l_5bc2f8:
	if ((*(char*) (e->entity_ptr + 0x20) & 1) != 0) {
		d2_ShowStatusBanner(*(char**) 0x143a580);
		goto l_5bc1d3;
	}
	idx = e->entity_ptr;
	e->is_selected = 1;
	if (idx == 0) {
		goto l_5bc1d3;
	}
	if (f.v3c != 0 || f.v4c != 0) {
		goto l_5bc370;
	}
	io_FormatTextBuffer((int) f.first_status_buffer, 0xee, f.trade_building);
	d2_ShowStatusBanner((f.first_status_buffer + 0xc));
	goto l_5bc1d7;
l_5bc370:
	i = (int) gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
	d2_ClearSelectedControl();
	if (gm_RandomFloat01() < 0.25f) {
		ob_TransportFromLager(
			*(int*) (i + 2),
			(char*) f.storage_object,
			(char*) f.trade_building,
			f.v3c,
			0,
			f.production_bonus,
			f.trade_town_index,
			flags
		);
	}
	else {
		ob_TransportFromLager(
			*(int*) (i + 2),
			(char*) f.storage_object,
			(char*) f.trade_building,
			f.v3c,
			0,
			1.0f,
			f.trade_town_index,
			flags
		);
	}
	goto l_5bc1d7;
l_5bc1d3:
l_5bc1d7:
	/* 0x5bc1d7: the selection table decides between layout and overlay */
	if (d2_HoveredWindow != ((int*) d2_Forms)[f.panel_form_word_offset + 2] || f.has_cart_selection == 0 ||
		io_LeftButtonPressed == 0) {
		goto l_5bcb2a;
	}
	if (f.v40 == 0 && f.v4c == 0) {
		goto l_5bcacf;
	}
	*&f.sale_multiplier = 1.0f;
	if (gm_RandomFloat01() < 0.25f) {
		*&f.sale_multiplier = f.production_bonus;
	}

	/* 0x5bc240: lay out every filled slot from its three owned rows */
	f.v1c = 0x10;
	f.v24 = (int) f.entity_slots;
l_5bc253:
	idx = *(int*) f.v24;
	if (idx == 0) {
		goto l_5bcab6;
	}
	if ((*(char*) (idx + 0x20) & 1) != 0) {
		goto l_5bcab6;
	}
	f.v98 = (int) gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
	f.v30 = (int) (((TRADE_INVENTORY_ENTITY_SLOT*) f.v24)->item_control_ids);
	for (f.v20 = 3; f.v20 != 0; f.v20--, f.v30 += 4) {
		j = *(int*) f.v30;
		if (j == -1) {
			continue;
		}
		slot_value = d2_Controls[j].f08 - 0xdf;
		if (f.v40 == 0) {
			i = 0;
		}
		else if (f.is_building_kind_10 == 0) {
			i = (gm_GetSeasonPrice(slot_value, f.trade_town_index) * *(float*) (f.trade_building + 0x49));
		}
		else {
			i = (gm_GetSeasonPrice(slot_value, f.trade_town_index) * 0.9);
		}
		if (flags == 2 || flags == 4) {
			i = gm_GetSeasonPrice(slot_value, (*(unsigned char*) (f.trade_building + 0x65)));
		}
		f.v10 = i;
		idx = 1;
		if (f.trade_town_index != 0 && gm_QueryEntities(*(int*) (f.trade_town_index + 0x14), 1, 0, slot_value) == 0) {
			idx = 0;
		}
		j = d2_GetControlValue(j);
		if (idx == 0) {
			goto l_5bca65;
		}
		if (j <= 0) {
			continue;
		}
		idx = gm_eval_SlotVoll(f.storage_object, slot_value, j);
		f.v28 = idx * i;
		f.vA4 = gm_ConvertUnitsToAmount(1, (gm_ActiveTownIndex));
		*&f.v84 = f.v28;
		if ((int) (*&f.v84 * *&f.sale_multiplier - *&f.v84) < f.vA4) {
			*&f.sale_multiplier = 1.0f;
		}
		if (f.market_stall_mode != 0) {
			if (d2_DispatchTutorialEvent(0x28, f.trade_building, 0, slot_value) == 0) {
				continue;
			}
			d2_DispatchTutorialInput(0x28, f.trade_building, 0, slot_value);
		}
		else if (f.cart_management_mode != 0) {
			if (d2_DispatchTutorialEvent(0x26, f.trade_building, 0, slot_value) == 0) {
				continue;
			}
			d2_DispatchTutorialInput(0x26, f.trade_building, 0, slot_value);
		}
		if (idx <= 0) {
			continue;
		}
		cm_SendSellObjekt(
			*(int*) (f.storage_object + 2),
			*(int*) (f.v98 + 2),
			slot_value,
			idx,
			f.trade_town_index,
			(*(float*) &f.v10 * *&f.sale_multiplier)
		);
		if (*&f.sale_multiplier == 1.0f) {
			io_FormatTextBuffer(
				(int) (f.dialog_workspace + 0x238),
				0xed,
				(int) (*(float*) &f.v28 * *&f.sale_multiplier - *(float*) &f.v28)
			);
			d2_ShowStatusBanner((f.dialog_workspace + 0x240));
			sb_PlayVoice(0, (int) "RollenKurz_s_01", 1, 0x3f, 0x7f, 0, 0);
		}
		d2_SetElementValue(*(int*) f.v30, 0, 0x64, 0);
		continue;
	l_5bca65:
		if (j <= 0) {
			continue;
		}
		io_FormatTextBuffer((int) (f.dialog_workspace + 0x238), 0xeb, slot_value + slot_value + 0x9a8);
		d2_ShowModalMessageBox((int) (f.dialog_workspace + 0x238), 0x100);
	}
l_5bcab6:
	f.v24 += 0xf0;
	f.v1c--;
	if (f.v1c != 0) {
		goto l_5bc253;
	}

l_5bcacf:
	ResetDisplayCounters();
	for (idx = 0x6f58b0; idx < 0x6f5a70; idx += 0x38) {
		if (*(int*) idx != -1) {
			d2_SetElementValue(*(int*) idx, 0, 0, 0);
		}
	}
	for (idx = 0x6f4f70; idx < 0x6f52f0; idx += 0x38) {
		if (*(int*) idx != -1) {
			d2_SetElementValue(*(int*) idx, 0, 0, 0);
		}
	}
	io_ClearInputState();
	goto l_5bcd16;

l_5bc3fa:
	/* 0x5bc3fa: without a container the slot flags are only toggled */
	if (f.has_active_item_slots != 0) {
		goto l_5bc453;
	}
	e = f.entity_slots;
	for (j = 0x10; j != 0; j--, e++) {
		if (e->entity_ptr == 0 || e->entity_control_id != d2_CurrentElementId) {
			continue;
		}
		if (!((*(char*) (e->entity_ptr + 0x20) & 1) != 0)) {
			e->is_selected = (e->is_selected == 0) ? 1 : 0;
		}
		else {
			d2_ShowStatusBanner(*(char**) 0x143a580);
		}
	}
	goto l_5bc1d3;

l_5bc453:
	/* 0x5bc453: the row id of the selection against the shared row tables */
	j = f.has_active_item_slots;
	idx = ((int*) d2_Forms)[f.panel_form_word_offset + 2];
	if (d2_HoveredWindow != idx || j == 0 || io_LeftButtonClicked == 0) {
		goto l_5bc5ce;
	}
	if (f.v4c != 0) {
		/* 0x5bc494: every trade entry of the current row */
		for (i = (int) d2_InventoryItemButtons; i < (int) ((char*) d2_InventoryItemButtons + 48); i += 8) {
			int slot;

			if (*(int*) (i + 4) == 0) {
				continue;
			}
			slot = (*(unsigned short*) *(int*) (i + 4));
			j = d2_GetControlValue(*(int*) i);
			if (j == 0) {
				continue;
			}
			if (f.v40 == 0) {
				*&f.v84 = 0.0f;
			}
			else if (f.is_building_kind_10 == 0) {
				*&f.v84 = gm_GetSeasonPrice(slot, f.trade_town_index) * *(float*) (f.trade_building + 0x49);
			}
			else {
				*&f.v84 = gm_GetSeasonPrice(slot, f.trade_town_index) * 0.9;
			}
			idx = 1;
			if (f.item_filter_object != 0 && gm_QueryEntities(*(int*) (f.item_filter_object + 0x14), 1, 0, slot) == 0) {
				idx = 0;
			}
			j = gm_eval_SlotVoll(f.storage_object, slot, j);
			if (idx == 0 || j == 0) {
				continue;
			}
			cm_SendSellObjekt(
				*(int*) (f.storage_object + 2),
				*(int*) (*(int*) 0x6f2f60 + 4),
				slot,
				j,
				f.trade_town_index,
				(*&f.v84)
			);
			d2_SetElementValue(*(int*) i, 0, 0x64, 0);
		}
		goto l_5bc1d3;
	}
	/* 0x5bc5a2: no trade entry, refresh the pick slot text */
	io_FormatTextBuffer((int) (f.dialog_workspace + 0x348), 0xef);
	d2_ShowModalMessageBox((int) (f.dialog_workspace + 0x348), 0x100);
	goto l_5bc1d3;

l_5bc5ce:
	if (d2_HoveredWindow != d2_InventoryPanelWindowId || io_LeftButtonClicked == 0 || f.has_active_item_slots != 0 ||
		f.v38 == 0) {
		goto l_5bc700;
	}
	if (f.v3c != 0 || f.v4c != 0) {
		goto l_5bc632;
	}
	io_FormatTextBuffer((int) f.second_status_buffer, 0xee, f.trade_building);
	d2_ShowStatusBanner((f.second_status_buffer + 0xc));
	goto l_5bc1d7;

l_5bc632:
	d2_ClearSelectedControl();
	if (gm_RandomFloat01() < 0.25f) {
		ob_TransportFromLager(
			*(int*) (*(int*) 0x6f2f60 + 4),
			(char*) f.storage_object,
			(char*) f.trade_building,
			f.v3c,
			(int) (gm_EntitySlotTable + (int) (gm_LocalPlayerSlot) * 0x21c),
			f.production_bonus,
			f.trade_town_index,
			flags
		);
	}
	else {
		ob_TransportFromLager(
			*(int*) (*(int*) 0x6f2f60 + 4),
			(char*) f.storage_object,
			(char*) f.trade_building,
			f.v3c,
			(int) (gm_EntitySlotTable + (int) (gm_LocalPlayerSlot) * 0x21c),
			1.0f,
			f.trade_town_index,
			flags
		);
	}
	for (idx = (int) d2_InventoryItemButtons; idx < (int) ((char*) d2_InventoryItemButtons + 48); idx += 8) {
		if (*(int*) (idx + 4) == 0) {
			continue;
		}
		d2_SetElementValue(*(int*) idx, 0, 0, 0);
	}
	io_ClearInputState();
	goto l_5bc1d7;

l_5bc700:
	/* 0x5bc700: bind the current row to its slot and lay its rows out */
	if (f.v3c == -1 || f.has_active_item_slots == 0 || io_LeftButtonPressed == 0) {
		goto l_5bc1d3;
	}
	e = f.entity_slots;
	for (i = 0; i < 16; i++, e++) {
		if (e->entity_ptr == 0 || e->entity_control_id != d2_CurrentElementId) {
			continue;
		}
		if ((*(char*) (e->entity_ptr + 0x20) & 1) != 0) {
			d2_ShowStatusBanner(*(char**) 0x143a580);
			continue;
		}
		e->is_selected = 1;
		f.v20 = e->entity_ptr;
	}
	if (f.v20 == 0) {
		goto l_5bc1d3;
	}
	for (idx = (int) d2_InventoryItemButtons; idx < (int) ((char*) d2_InventoryItemButtons + 48); idx += 8) {
		int slot;

		f.vA4 = (int) gm_QueryEntities(*(int*) (f.v20 + 0x14), 1, 0, 0x1dd);
		if (*(int*) (idx + 4) == 0) {
			continue;
		}
		slot = (*(unsigned short*) *(int*) (idx + 4));
		j = d2_GetControlValue(*(int*) idx);
		if (j == 0) {
			continue;
		}
		if (f.v40 == 0) {
			*&f.v84 = 0.0f;
		}
		else if (f.is_building_kind_10 == 0) {
			*&f.v84 = gm_GetSeasonPrice(slot, f.trade_town_index) * *(float*) (f.trade_building + 0x49);
		}
		else {
			*&f.v84 = gm_GetSeasonPrice(slot, f.trade_town_index) * 0.9;
		}
		j = gm_eval_SlotVoll(f.vA4, slot, j);
		if (j == 0) {
			continue;
		}
		cm_SendSellObjekt(*(int*) (f.vA4 + 2), *(int*) (*(int*) 0x6f2f60 + 4), slot, j, f.trade_town_index, (*&f.v84));
		d2_SetElementValue(*(int*) idx, 0, 0x64, 0);
	}
	goto l_5bc1d7;

l_5bcb2a:
	/* 0x5bcb2a: the second overlay pass over the same selection row */
	if (f.current_element_id != d2_InventoryPanelWindowId) {
		goto l_5bcd16;
	}
	if (io_LeftButtonPressed == 0) {
		goto l_5bcd16;
	}
	if (f.has_active_item_slots != 0) {
		goto l_5bcd16;
	}
	if (f.has_cart_selection == 0) {
		goto l_5bcd16;
	}
	if (f.v40 == 0 && f.v4c == 0) {
		goto l_5bcd16;
	}
	f.v10 = (int) f.entity_slots;
	f.v28 = 0x10;
l_5bcb82:
	idx = *(int*) f.v10;
	if (idx == 0) {
		goto l_5bcc9f;
	}
	if ((*(char*) (idx + 0x20) & 1) != 0) {
		goto l_5bcc9f;
	}
	h = gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
	f.v30 = f.v10 + 0xd8;
	for (f.v1c = 3; f.v1c != 0; f.v1c--, f.v30 += 4) {
		j = *(int*) f.v30;
		if (j == -1) {
			continue;
		}
		slot_value = d2_Controls[j].f08 - 0xdf;
		if (f.trade_town_index != 0 && gm_QueryEntities(*(int*) (f.trade_town_index + 0x14), 1, 1, slot_value) == 0) {
			continue;
		}
		f.v38 = d2_GetControlValue(j);
		if (f.v38 <= 0) {
			continue;
		}
		f.v38 = gm_CheckInventoryCapacity(gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c, slot_value, f.v38);
		if (f.v38 <= 0) {
			continue;
		}
		cm_SendSellObjekt(
			*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c),
			slot_value,
			h->entity_id.s32,
			f.v38,
			f.v24,
			0
		);
		d2_SetElementValue(j, 0, 0x64, 0);
	}
l_5bcc9f:
	f.v10 += 0xf0;
	if (--f.v28 != 0) {
		goto l_5bcb82;
	}
	ResetDisplayCounters();
	for (idx = 0x6f58b0; idx < 0x6f5a70; idx += 0x38) {
		if (*(int*) idx != -1) {
			d2_SetElementValue(*(int*) idx, 0, 0, 0);
		}
	}
	for (idx = 0x6f4f70; idx < 0x6f52f0; idx += 0x38) {
		if (*(int*) idx != -1) {
			d2_SetElementValue(*(int*) idx, 0, 0, 0);
		}
	}
	io_ClearInputState();
	goto l_5bcd16;

l_5bcd16:
	/* 0x5bcd16: the selection flags of the panel row */
	if (f.trade_control_id != -1) {
		if (f.has_cart_selection == 0) {
			if (f.v38 == 0) {
				goto l_5bcd7b;
			}
			if (f.is_building_kind_10 != 0) {
				goto l_5bcd7b;
			}
			if (*(short*) (f.trade_building + 0x27) != (short) gm_LocalPlayerSlot) {
				goto l_5bcd7b;
			}
		}
		else {
			if (f.v38 != 0) {
				goto l_5bcd7b;
			}
		}
		{
			int k;
			k = f.trade_control_offset;
			*(int*) ((int) d2_Controls + k + 0x4c) = 1;
			*(int*) ((int) d2_Controls + k + 0x50) = 0;
		}
		*(int*) ((int) d2_Controls + f.trade_control_offset + 0x1c0) = 3;
		goto l_5bcd9a;
	l_5bcd7b:
		{
			int k;
			k = f.trade_control_offset;
			*(int*) ((int) d2_Controls + k + 0x4c) = 0;
			*(int*) ((int) d2_Controls + k + 0x50) = 1;
		}
	}
l_5bcd9a:

	/* 0x5bcd9a: the dialog status of the current trade row */
	switch (d2_DialogButtonAction) {
	case 0x527:
		if (d2_ShowModalMessageBox(*(int*) 0x143a5a4, 0x101) == 0) {
			goto l_5bd632;
		}
		if (f.v38 == 0) {
			goto l_5bceb8;
		}
		if (f.v40 != 0) {
			goto l_5bd632;
		}
		/* 0x5bcdeb: the owner rows of the two 0x38-stride tables */
		for (idx = 0x6f58b0; idx < 0x6f5a70; idx += 0x38) {
			if (*(int*) idx == -1) {
				continue;
			}
			j = d2_GetControlValue(*(int*) idx);
			if (j > 0) {
				cm_SendSellObjekt(-1, *(int*) (f.storage_object + 2), *(int*) (idx - 0x10), j, (gm_ActiveTownIndex), 0);
				d2_SetElementValue(*(int*) idx, 0, *(int*) (idx + 0x20), 0);
			}
			else if (j < 0) {
				cm_RequestClearLagerslot(*(int*) (f.storage_object + 2), *(int*) (idx - 0x10));
			}
		}
		for (idx = 0x6f4f70; idx < 0x6f52f0; idx += 0x38) {
			if (*(int*) idx == -1) {
				continue;
			}
			j = d2_GetControlValue(*(int*) idx);
			if (j > 0) {
				cm_SendSellObjekt(-1, *(int*) (f.storage_object + 2), *(int*) (idx - 0x10), j, (gm_ActiveTownIndex), 0);
				d2_SetElementValue(*(int*) idx, 0, *(int*) (idx + 0x20), 0);
			}
			else if (j < 0) {
				cm_RequestClearLagerslot(*(int*) (f.storage_object + 2), *(int*) (idx - 0x10));
			}
		}
		goto l_5bd632;

	l_5bceb8:
		/* 0x5bceb8: the three owned rows of every filled slot */
		if (f.has_cart_selection == 0) {
			goto l_5bd632;
		}
		f.v24 = 0;
		f.v10 = (int) f.entity_slots;
	l_5bced7:
		idx = *(int*) f.v10;
		if (idx != 0) {
			f.vA4 = (int) gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
			f.v30 = f.v10 + 0xd8;
			for (f.v1c = 3; f.v1c != 0; f.v1c--, f.v30 += 4) {
				if (*(int*) f.v30 == -1) {
					continue;
				}
				slot_value = d2_Controls[*(int*) f.v30].f08 - 0xdf;
				j = d2_GetControlValue(*(int*) f.v30);
				if (j <= 0) {
					continue;
				}
				cm_SendSellObjekt(-1, *(int*) (f.vA4 + 2), slot_value, j, (gm_ActiveTownIndex), 0);
				d2_SetElementValue(*(int*) f.v30, 0, ((int*) (f.inventory_stats_body + 0x64))[f.v24], 0);
			}
		}
		f.v24++;
		f.v10 += 0xf0;
		if (f.v24 < 0x10) {
			goto l_5bced7;
		}
		goto l_5bd632;
	case 2:
	l_5bcf9f:
		/* 0x5bcf9f: the row record of the transport dialog */
		f.current_element_id = d2_CurrentElementId;
		if (f.current_element_id == f.destination_button_id) {
			memset(f.dialog_workspace, 0, 0x50);
			*(int*) (f.dialog_workspace + 4) = 0x400;
			*(int*) (f.dialog_workspace + 0x10) = 0;
			*(int*) (f.dialog_workspace + 0xc) = 0x40000001;
			*(int*) (f.dialog_workspace + 8) = 0xf07d7fb0;
			d2_SetFormVisibility(f.panel_form_id, 0);
			j = 0;
			e = f.entity_slots;
			for (i = 0x10; i != 0; i--, e++) {
				if (e->entity_ptr != 0 && e->is_selected != 0) {
					((int*) f.selected_entity_list)[j] = e->entity_ptr;
					j++;
				}
			}
			io_FormatTextBuffer((int) (f.dialog_workspace + 0x138), 0xce, j, 0xc10);
			idx = d2_RunCityScrollMapDialog(0x11, (int) f.dialog_workspace, (int) (f.dialog_workspace + 0x138), 0, 0);
			if (idx == 0 || idx == entity) {
				goto l_5bd26b;
			}
			f.v10 = 0;
			if (gm_CheckEntityType(idx) != 0) {
				goto l_5bd177;
			}
			if (gm_CheckEntityType(entity) != 0) {
				goto l_5bd177;
			}
			/* 0x5bd0a1: sum the row heights of every slot for this dialog */
			e = f.entity_slots;
			for (f.v1c = 0x10; f.v1c != 0; f.v1c--, e++) {
				if (e->entity_ptr == 0 || e->is_selected == 0) {
					continue;
				}
				if (*(char*) idx == 0x47 && *(short*) e->entity_ptr != 0x136) {
					io_FormatTextBuffer((int) (f.dialog_workspace + 0x138), 0xe9);
					d2_ShowModalMessageBox((int) (f.dialog_workspace + 0x138), 0x100);
					continue;
				}
				if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
					i = (*(d2_VisitedBuilding != 0 ? (unsigned char*) d2_VisitedBuilding : d2_InteriorBuilding));
					if (g_entity_type_table[i + i * 0x24c] == 0x1e || g_entity_type_table[i + i * 0x24c] == 0x1d) {
						goto l_5bd135;
					}
				}
				d3snd_PlayWorkerOrderVoice();
			l_5bd135:
				cm_CompleteAction0x0f(e->entity_ptr);
				f.v10 += cm_DispatchCartTransfer((gm_LocalPlayerSlot), e->entity_ptr, flags, idx);
			}
			goto l_5bd240;

		l_5bd177:
			/* 0x5bd177: the same sum over a non-dialog entity list */
			e = f.entity_slots;
			for (f.v1c = 0x10; f.v1c != 0; f.v1c--, e++) {
				if (e->entity_ptr == 0 || e->is_selected == 0) {
					continue;
				}
				if (*(char*) idx == 0x47 && *(short*) e->entity_ptr != 0x136) {
					io_FormatTextBuffer((int) (f.dialog_workspace + 0x138), 0xe9);
					d2_ShowModalMessageBox((int) (f.dialog_workspace + 0x138), 0x100);
					continue;
				}
				if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
					i = (*(d2_VisitedBuilding != 0 ? (unsigned char*) d2_VisitedBuilding : d2_InteriorBuilding));
					if (g_entity_type_table[i + i * 0x24c] == 0x1e || g_entity_type_table[i + i * 0x24c] == 0x1d) {
						goto l_5bd207;
					}
				}
				d3snd_PlayWorkerOrderVoice();
			l_5bd207:
				cm_CompleteAction0x0f(e->entity_ptr);
				f.v10 += cm_DispatchCartTransfer((gm_LocalPlayerSlot), e->entity_ptr, flags, idx);
			}

		l_5bd240:
			if (f.v10 > 0) {
				io_FormatTextBuffer((int) (f.dialog_workspace + 0x138), 0xe3, f.v10);
				d2_ShowStatusBanner((f.dialog_workspace + 0x138));
			}
		l_5bd26b:
			d2_SetFormVisibility(f.panel_form_id, 1);
			goto l_5bd62f;
		}
		/* 0x5bd27c: the selected row, routed by the dialog that owns it */
		if (f.current_element_id == f.repair_button_id && (signed char) gm_ClientModeFlags >= 0) {
			/* 0x5bd295: weighted height of every filled slot */
			f.max_condition_loss = 0;
			f.v20 = 0;
			f.v24 = 0;
			e = f.entity_slots;
			f.v1c = 0x10;
			do {
				if (e->entity_ptr != 0 && e->is_selected != 0) {
					f.v98 = 0x64 - *(unsigned char*) (e->entity_ptr + 0x12);
					if (f.v98 > f.max_condition_loss) {
						f.max_condition_loss = f.v98;
					}
					f.v20 =
						((float) f.v98 * (eval_ObjektPreis2Credits(*(unsigned short*) (e->entity_ptr), 0x64) * 0.008f) +
						 (float) f.v20);
					f.v24++;
				}
				e++;
			} while (--f.v1c != 0);
			if (f.v24 == 0) {
				goto l_5bd632;
			}
			/* 0x5bd32c: the 0x7f4c00 box record and its text */
			f.repair_time_hour = gm_GameTimeHour;
			f.repair_time_slice = gm_GameTimeSliceDword;
			f.repair_time_start = gm_CurrentYear;
			*(short*) &f.repair_time_tail = gm_GameTimeTailWord;
			gm_AddTime((int) &f.repair_time_start, 0, f.max_condition_loss * 4, 0);
			gm_PackGameTime((int) &f.repair_time_start, (int) &f.packed_repair_time);
			io_FormatTextBuffer(
				(int) (f.dialog_workspace + 0x348),
				0xdd,
				f.v20,
				f.v24,
				(int) ((signed char*) &f.packed_repair_time)[0],
				(int) ((signed char*) &f.packed_repair_time)[1],
				(int) *(short*) ((char*) &f.packed_repair_time + 2)
			);
			if (d2_ShowModalMessageBox((int) (f.dialog_workspace + 0x348), 0x101) == 0) {
				goto l_5bd632;
			}
			if (gm_CheckEntityStock(
					(int) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c),
					f.v20,
					gm_ActiveTownIndex
				) == 0) {
				goto l_5bd632;
			}
			cm_RequestMoveCredits(
				-1,
				*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c),
				f.trade_town_index,
				f.v20
			);
			/* 0x5bd440: one 0x500bb0 row box per filled slot */
			e = f.entity_slots;
			f.v1c = 0x10;
			do {
				if (e->entity_ptr != 0 && e->is_selected != 0) {
					memset(f.dialog_workspace + 0x50, 0, 0xf8);
					f.dialog_workspace[0x54] = 0x10;
					f.dialog_workspace[0x86] = 1;
					*(int*) (f.dialog_workspace + 0x5c) = *(int*) ((char*) entity + 1);
					*(int*) (f.dialog_workspace + 0x58) = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
					*(int*) (f.dialog_workspace + 0x78) = gm_CurrentYear;
					*(int*) (f.dialog_workspace + 0x7c) = gm_GameTimeHour;
					*(int*) (f.dialog_workspace + 0x80) = gm_GameTimeSliceDword;
					*(short*) (f.dialog_workspace + 0x84) = gm_GameTimeTailWord;
					gm_AddTime((int) (f.dialog_workspace + 0x78), 0, 0, 0xa);
					*(int*) (f.dialog_workspace + 0xa8) = *(int*) (e->entity_ptr + 2);
					/* the record was zeroed above, so this byte store still leaves 4 */
					f.dialog_workspace[0xb4] = 4;
					*(int*) (f.dialog_workspace + 0xd4) = 1;
					*(int*) (f.dialog_workspace + 0xac) = 0x64 - *(unsigned char*) (e->entity_ptr + 0x12);
					cm_SendCopyEntityData((int) (f.dialog_workspace + 0x50));
				}
				e++;
			} while (--f.v1c != 0);
		}
		else if (f.current_element_id == f.new_cart_button_id && (signed char) gm_ClientModeFlags >= 0) {
			/* 0x5bd550: the slot list of the owning dialog is redrawn */
			d2_SetFormVisibility(f.panel_form_id, 0);
			d2_ShowNewCartDialog(f.max_condition_loss);
			d2_SetFormVisibility(f.panel_form_id, 1);
			if (f.v94 == 0) {
				goto l_5bd632;
			}
			if (*(unsigned char*) f.v94 == 5) {
				f.v38 = d2_SyncWareProduktionSlotGrid(f.trade_building, f.storage_object);
				d2_RefreshWorkshopInventoryGrids(f.panel_form_id, 1, 1, f.trade_building);
			}
			else if (*(unsigned char*) f.v94 == 0x11) {
				f.v38 = d2_SyncProduktionSlotGrid(f.trade_building, f.storage_object);
				d2_DrawProduktionSlotGrid(f.panel_form_id, 1, 1, f.trade_building, (short*) f.storage_object);
			}
		}
		else if (f.current_element_id == f.sell_button_id && (signed char) gm_ClientModeFlags >= 0) {
			/* 0x5bd5e7: every filled slot of the panel as a pointer list */
			i = 0;
			j = 0;
			e = f.entity_slots;
			for (;;) {
				if (i >= 0x20) {
					break;
				}
				if (e->entity_ptr != 0 && e->is_selected != 0) {
					((int*) (f.dialog_workspace + 0x448))[i] = e->entity_ptr;
					i++;
				}
				e++;
				if (++j >= 0x10) {
					break;
				}
			}
			d2_SellObjectsDialog(i, (int) (f.dialog_workspace + 0x448));
		}
	}

l_5bd62f:
l_5bd632:
	/* 0x5bd632: release the dialog selection and hand the panel back */
	i = f.trade_building;
	if (*(short*) (i + 0x27) != (short) gm_LocalPlayerSlot) {
		if (f.repair_button_id != -1) {
			d2_SetSlotVisibility(f.repair_button_id, 0);
		}
		if (f.new_cart_button_id != -1) {
			d2_SetSlotVisibility(f.new_cart_button_id, 0);
		}
		if (f.sell_button_id != -1) {
			d2_SetSlotVisibility(f.sell_button_id, 0);
		}
	}
	if (d2_GetControlValue(f.option_control_id) != 0) {
		d2_SetSlotVisibility(d2_Windows[d2_InventoryPanelWindowId].id, 1);
		d2_SetForm(f.panel_form_id, 2);
		d2_SetSlotVisibility(d2_Windows[d2_CurrentWindowId].id, 0);
	}
	else {
		d2_SetSlotVisibility(d2_Windows[d2_InventoryPanelWindowId].id, 0);
		d2_SetForm(f.panel_form_id, 2);
		d2_SetSlotVisibility(d2_Windows[d2_CurrentWindowId].id, 1);
	}
	if (f.v3c != 0 && f.v38 != 0) {
		d2_CalcTradeCartCost(f.trade_building, f.production_bonus, flags);
	}
	else {
		d2_PendingTradeCartCostDelta = 0;
	}
	if (main_RunFrameLoop((void*) d2_RunTradeTransportPanel, 0x657c7) != 0) {
		goto l_5bb193;
	}
	d2_CloseInventoryPanel();
	ResetDisplayCounters();
	d2_DestroyForm(f.panel_form_id);
	d2_PendingTradeCartCostDelta = 0;
	if (f.market_stall_mode != 0) {
		d2_DestroyForm(f.v94);
		sv_SelectedBuilding = (char*) f.original_building;
	}
	d2_DispatchTutorialInput(0x23, 0, 1, 0);
	return 0;
}
