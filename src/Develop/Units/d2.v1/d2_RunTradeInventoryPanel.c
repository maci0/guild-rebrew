#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/d2_form_window.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
#define CTRL(n, off) (((int (*)[0xbb]) d2_Controls)[n][(off) / 4])
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
int d2_LoadForm(short, short, char*);
void d2_CenterDialogWindows(int);
void d2_DispatchTutorialInput(int, char*, int, int);
int d2_SetForm(int, int);
int d2_CreateButtonRow(int, int, int*, int, ...);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
void d2_DrawPanelFrame(int, int, int);
int io_AppendText(char*, ...);
void d2_ResetBuildingUiSlots(void);
void d2_SetOverlayAnimation(int, int);
int d2_AddElementToWindow(short, short, int, int);
void d2_OpenEntityQuickSlots(int, int, int, short, int);
int gm_HasActiveSpecialObject(char*, int);
int d2_BuildProduktionSlotGrid(int, int);
int d2_LayoutProduktionSlotGrid(int, int, int, int);
int d2_SyncWareProduktionSlotGrid(int, int);
int d2_RefreshWorkshopInventoryGrids(int, int, int, int);
int d2_SyncProduktionSlotGrid(int, int);
int gm_IsWarehouse(int);
int gm_CanTradeWithObject(int, int);
void d2_CloseWindow(int);
int he_StartHandlungSearch(int, int, int, int, int, ...);
int d2_AddWindowValueGauge(int, ...);
int d2_CreateChildWindow(short, short, short, short, int, int);
int d2_SetElementFont(int, int);
int he_fn_Handlung(void);
int gm_NextEntityQueryMatch(void);
void io_FormatTextBuffer(int, int, ...);
int cm_BeginPacketFieldDelta(char*, int);
int cm_AppendCommandSyncField(int, int, int, void*);
void cm_SendSetAttribute(void);
void d2_ShowStatusBanner(int);
int d2_SetControlText(int, int);
int d2_SetFormVisibility(int, int);
void d2_RunTradeRouteEditor(char*);
int d2_GetControlValue(int);
int gm_GetStorageSlotCapacity(int, int);
int d2_AddWindowField(int, int, int, int, int);
int d2_UpdateActiveItemSlots(void);
void d2_AddDisplayCounter(int key, int amt);
int d2_CanCloseWindowDuringTutorial(void);
void d3_EndCameraAndUiMode(void);
float gm_GetSeasonPrice(int, unsigned char);
float gm_RandomFloat01(void);
int ob_TransportFromLager(int, int, int, int, int, float, int, int);
int d2_ShowModalMessageBox(int, int);
int gm_CheckInventoryCapacity(char*, int, int);
int gm_AddTime(int, int, int, int);
int gm_PackGameTime(int, int);
int cm_RequestMoveCredits(int, int, char, int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int cm_RequestChrWalkToDummy(int, int, int, int);
int cm_SendCopyEntityData(int);
float eval_ObjektPreis2Credits(int, int);
int sb_PlayVoice(int, int, int, int, int, int, int);
int gm_CheckEntityStock(int, int, char);
int d2_SellObjectsDialog(int, int);
int cm_DispatchCartTransfer(int, int, int, int);
void cm_CompleteAction0x0f(int);
void d2_CalcTradeCartCost(int, float, int);
int gm_eval_SlotVoll(int, int, int);
int gm_ConvertUnitsToAmount(int, unsigned char);
int cm_RequestClearLagerslot(int, int);
int d2_RunCityScrollMapDialog(int, int, int, int, int);
int gm_CheckEntityType(int);
void d3snd_PlayWorkerOrderVoice(void);
void gm_CalcEntityInventoryStats(int, int*);
int main_RunFrameLoop(int, int);

/* One 0xf0-byte inventory entity slot. Only the eight bytes at +0x0c..+0x18
   and the two three-int arrays at +0xd8 are written by the native body so far;
   everything between them is still an unnamed region. */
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
 * Frame offsets: scalars 0x00..0xb8, repair clock 0xb8, button ids 0xd4,
 * type ids 0xf0, x offsets 0x10c, scroll buttons 0x130, row ids 0x138,
 * entity stats 0x158, dialog workspace 0x210, 16 entity slots of 0xf0 at
 * 0x6d8, two 0x100 text buffers at 0x15d8/0x16d8, int[32] at 0x17d8.
 */
typedef struct TRADE_ENTITY_STATS {
	int slot_count;
	int ware_count;
	int capacity[16];
	unsigned short ware[16];
	int quantity[16];
	int v0A8;
	int v0AC;
	int load_value;
	int storage_kind;
} TRADE_ENTITY_STATS;

/* the repair clock block and the element under the cursor */
typedef struct {
	int repair_time_start;
	int repair_time_hour;
	int repair_time_slice;
	int repair_time_tail;
	int packed_repair_time;
	int max_condition_loss;
	int current_element_id;
} TRADE_PANEL_STATE;

/* control ids filled by d2_CreateButtonRow */
typedef struct {
	int destination_row_id;
	int repair_row_id;
	int new_cart_row_id;
	int sell_row_id;
	int v148;
	int v14C;
	int v150;
	int v154;
} TRADE_PANEL_ROW_IDS;

typedef struct {
	char first_status_buffer[0x100];
	char second_status_buffer[0x100];
	char selected_entity_list[0x80];
} TRADE_PANEL_BUFFERS;

extern char str_empty[];
extern char* g_entity_type_table;
extern unsigned char cm_LastCartEscortCount;
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/client_types.h"
extern char d2_WareOutputLanes[];
extern Slot_778da0 d2_StockUiSlots[16];
extern Slot_778da0 d2_TradeCartUiSlots[8];
extern char* d2_InventoryPanelEntity;
extern int d2_SelectedEntityUiFlags;
extern D2_FORM_RECORD d2_Forms[];
static const float flt_0_008 = 0.008f;
extern int d2_InfoPanelChildWindowId;
extern int d2_PendingTradeCartCostDelta;
extern D2_ITEM_BUTTON d2_InventoryItemButtons[6];
extern int d2_ScrollbarDownButtonId;
extern char* d2_SelectedBuilding;
#define ADDR_772500 ((int) &d2_FileObjTable)
#define ADDR_779130 ((int) d2_StockUiSlots + 0x390)
#define ADDR_665EE8 ((int) &flt_0_008)
#define ADDR_68AED0 "RollenKurz_s_01"
#define TRADE_ITEM_FORMAT "%s~ %li %s"
#define ADDR_6ABB00 ((int) &d2_InfoPanelChildWindowId)
#define TRADE_MARKET_ENTITY ((int) &gm_MarketEntity)
#define ADDR_774698 ((int) &d2_PendingTradeCartCostDelta)
#define ADDR_775318 ((int) &d2_InventoryPanelEntity)
#define ADDR_778DB0 ((int) d2_StockUiSlots + 0x10)
#define ADDR_7796F0 ((int) d2_TradeCartUiSlots + 0x10)
#define ADDR_7798B0 ((int) &d2_TradeCartUiSlots + 0x1d0)
#define ADDR_1038148 ((int) d2_Forms + 0x8)
#define TRADE_NEW_CART_TEXT ((int) txt_TextEntries + 0x344)
#define TRADE_REPAIR_TEXT ((int) txt_TextEntries + 0x348)
#define TRADE_DESTINATION_TEXT ((int) txt_TextEntries + 0x34c)
#define TRADE_SELL_TEXT ((int) txt_TextEntries + 0x350)
#define ADDR_14A5704 ((int) txt_TextEntries + 0x3e4)
#define TRADE_ITEM_NAMES ((int) txt_TextEntries + 0x26a0)
#define TRADE_ITEM_SUFFIX ((int) txt_TextEntries + 0xffa0)
#define TRADE_ROUTE_FLAG_CLEAR_TEXT ((int) txt_TextEntries + 0x10ba8)
#define TRADE_ROUTE_FLAG_SET_TEXT ((int) txt_TextEntries + 0x10bac)
#define TRADE_SELECTED_UI_FLAGS ((int) &d2_SelectedEntityUiFlags)
#define TRADE_ROUTE_DEFAULT_NAME ((int) txt_TextEntries + 0x10b64)
#define TRADE_BANNER_TEXT ((int) txt_TextEntries + 0x3c0)
#define TRADE_FORM_NAME ((int) "Handel\\Handel_Transport")
#define TRADE_STALL_FORM_NAME ((int) "panel\\infopanel_marktstand")
#include "Develop/Units/vfs/txt_text_ids.h"
/* ADDRESS: GOLD 0x005af320 */
/* ADDRESS: GOLDDE 0x005af1d0 */
int d2_RunTradeInventoryPanel(int buildingArg, int modeFlags)
{
	TRADE_PANEL_STATE panel;
	struct {
		int down;
		int up;
	} scroll_ids;
	TRADE_PANEL_ROW_IDS row_ids;
	char dialog_workspace[0x4c8];
	TRADE_INVENTORY_ENTITY_SLOT entity_slots[16];
	TRADE_PANEL_BUFFERS buffers;
	struct {
		int panel_form_id;
		int v38;
		int v3c;
		int v40;
		int item_filter_object;
		int has_cart_selection;
		int v4c;
		float production_bonus;
		int repair_button_id;
		int sell_button_id;
	} s1;
	struct {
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
		float storage_sale_price;
		int previous_option_value;
		int storage_prototype;
		int v98;
		int trade_control_offset;
		int destination_button_id;
	} s3;
	struct {
		int trade_control_id;
		int form_text_control_id;
	} s5;
	char escort_sync_storage;
	int vA4;
	int sold;
	int trade_town_index;
	int v30;

	int trade_building;
	int storage_object;
	int v1c;
	int row_qty;
	int v20;
	int v24;
	int v10;
	int unit_price;
	int row_a;
	int row_b;
	int v28_i;
	int rp;
	int sp;
	float v28_fl;
	int idx;
	int i;
	int j;
	OBJECT_INSTANCE* h;
	int slot_value;
	float repair_price;
	TRADE_INVENTORY_ENTITY_SLOT* e;

	storage_object = 0;
	s1.item_filter_object = 0;
	s3.storage_prototype = 0;
	s3.original_building = buildingArg;
	s3.v88 = 0;
	{
		int item_x_offsets[9] = {0x51, 0, 0, 0x30, 0x71, 0, 0x11, 0x52, 0x93};
		TRADE_ENTITY_STATS stats = {0};
		s1.v38 = 0;
		s3.is_building_kind_10 = 0;
		s1.v40 = 0;
		s1.v3c = 0;
		s1.v4c = 0;
		s3.has_active_item_slots = 0;
		s1.production_bonus = 1.0f;
		s3.previous_option_value = -1;
		{
			int building_button_ids[7] = {-1, -1, -1, -1, -1, -1, -1};
			int building_type_ids[7] = {0x95, 0x92, 0x93, 0x94, 0x97, 0x96, 0x2db};
			vA4 = -1;
			trade_building = buildingArg;
			s3.market_stall_mode = modeFlags & 8;
			if (s3.market_stall_mode != 0) {
				vA4 = d2_LoadForm(d2_ViewportWidth - 0x68, 0x106, (char*) TRADE_STALL_FORM_NAME);
				for (i = 0; i < 7; i++) {
					int d;

					d = d2_CreateWindowTextButton(
						0,
						0xc + i * 0x18,
						(int) txt_TextEntries[TXT_ROUTING_CATEGORY_LABELS + i]
					);
					building_button_ids[i] = d;
					if (*(unsigned short*) *(int*) ((int) &sv_SelectedBuilding) == building_type_ids[i]) {

						CTRL(d, 0x28) = 1;
						CTRL(d, 0x2c) = 1;
					}
				}
				trade_building = *(int*) TRADE_MARKET_ENTITY;
			}

			*(char*) ((int) &cm_LastCartEscortCount) = 0;
			idx = *(unsigned char*) trade_building;
			s3.building_prototype = *(int*) ((int) &g_entity_type_table) + idx + idx * 0x24c;

			if (*(int*) ((int) &sv_SelectedBuilding) != 0) {
				s3.cart_management_mode = modeFlags & 1;
				if (s3.cart_management_mode != 0) {
					/* 0x5bab5a: refresh slot 0xff, then the 0x2a and 0x116 rows */
					s1.item_filter_object =
						(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 2, 0, 0xff, 6);
					storage_object =
						(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 2, 4, 5, 6);
					if (storage_object == 0) {
						storage_object =
							(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 1, 4, 0x11);
						if (storage_object == 0) {
							storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x2a, 6);
							if (storage_object == 0) {
								storage_object =
									(int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x116, 6);
							}
						}
					}
				}
				else if (modeFlags == 2) {
					/* 0x5babe5: the a2 == 2 / a2 == 4 rows, nothing otherwise */
					storage_object = (int)
						gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), modeFlags, 0, 0x1db, 6);
				}
				else if (modeFlags == 4) {
					storage_object =
						(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 2, 0, 0x1dc, 6);
				}
				else {
					goto l_after;
				}
			}
			else {
				s3.cart_management_mode = modeFlags & 1;
				if (s3.cart_management_mode != 0) {
					/* 0x5bac1b: entity slot rows without an open container */
					storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x2a, 6);
					if (storage_object == 0) {
						storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x116, 6);
					}
				}
				else if (modeFlags == 2) {
					storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), modeFlags, 0, 0x1db, 6);
				}
				else if (modeFlags == 4) {
					storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x1dc, 6);
				}
				else {
					goto l_after;
				}
			}
			if (storage_object == 0) {
				goto l_after;
			}

			/* 0x5bac7d: the packet header word indexes the 0x41-byte record table */
			{
				int pk;

				pk = *(unsigned short*) (char*) storage_object;
				s3.storage_prototype = pk + (*(int*) ((int) &g_item_def_table) + (pk << 6));
			}

		l_after:
			/* 0x5bac98: clear the 16 entity slots */
			for (i = 0; i < 16; i++) {
				entity_slots[i].entity_control_id = -1;
				entity_slots[i].child_window_id = -1;
				entity_slots[i].entity_gauge_id = -1;
				entity_slots[i].entity_icon_id = -1;
				entity_slots[i].entity_ptr = 0;
				entity_slots[i].action_ptr = 0;
				entity_slots[i].is_selected = 0;
				for (j = 0; j < 3; j++) {
					entity_slots[i].item_control_ids[j] = -1;
					entity_slots[i].item_capacity_gauge_ids[j] = -1;
				}
			}

			/* 0x5bacd6: open the panel window and select its fourth page */
			d2_DispatchTutorialInput(0x23, (char*) buildingArg, 0, 0);
			s1.panel_form_id = d2_LoadForm(0, 0, (char*) TRADE_FORM_NAME);
			d2_CenterDialogWindows(s1.panel_form_id);
			d2_SetForm(s1.panel_form_id, 4);

			if (s3.cart_management_mode != 0) {
				/* 0x5bad0e: four row ids through the shared layout helper */
				d2_CreateButtonRow(
					*(int*) ((int) &d2_CurrentWindowId),
					0,
					&row_ids.destination_row_id,
					4,
					*(int*) TRADE_DESTINATION_TEXT,
					*(int*) TRADE_REPAIR_TEXT,
					*(int*) TRADE_NEW_CART_TEXT,
					*(int*) TRADE_SELL_TEXT
				);
				s3.destination_button_id = row_ids.destination_row_id;
				s3.new_cart_button_id = row_ids.new_cart_row_id;
				s1.sell_button_id = row_ids.sell_row_id;
				trade_town_index = *(unsigned char*) &gm_ActiveTownIndex;
				s1.repair_button_id = row_ids.repair_row_id;
			}
			else {
				/* 0x5bad6d: one row id, then the entity's own selection field */
				d2_CreateButtonRow(
					*(int*) ((int) &d2_CurrentWindowId),
					0,
					&row_ids.destination_row_id,
					1,
					*(int*) TRADE_DESTINATION_TEXT
				);
				s3.destination_button_id = row_ids.destination_row_id;
				s1.repair_button_id = -1;
				s3.new_cart_button_id = -1;
				s1.sell_button_id = -1;
				trade_town_index = *(int*) (trade_building + 0x65);
			}

			/* 0x5bada3: page zero, then the transport-entity branch */
			d2_SetForm(s1.panel_form_id, 0);

			if (modeFlags == 2) {
				s1.v40 = 1;
				s1.production_bonus = gm_CalcLevelProductionBonus(*(unsigned short*) ((int) &gm_LocalPlayerSlot));
			}
			else if (modeFlags == 4) {
				s1.v3c = 1;
				s1.production_bonus = gm_CalcLevelProductionBonus(*(unsigned short*) ((int) &gm_LocalPlayerSlot));
			}
			else if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
				if (*(char*) s3.building_prototype == 0xa) {
					s3.is_building_kind_10 = 1;
					/* 0x5bae4e: the owner lookup now goes through the building the search returns */
					s3.original_building = (int) gm_StartFilteredEntitySearch(1, 0, 0x44);
					s1.v40 = 1;
					s1.production_bonus = gm_CalcLevelProductionBonus(*(unsigned short*) ((int) &gm_LocalPlayerSlot));
				}
				s1.v3c = 1;
				if (s1.repair_button_id != -1) {
					d2_SetSlotVisibility(s1.repair_button_id, 0);
				}
				if (s3.new_cart_button_id != -1) {
					d2_SetSlotVisibility(s3.new_cart_button_id, 0);
				}
				if (s1.sell_button_id != -1) {
					d2_SetSlotVisibility(s1.sell_button_id, 0);
				}
			}
			else {
				s1.v4c = 1;
			}

			d2_SetForm(s1.panel_form_id, 0);

			/* 0x5baec2: status-line message id for the current container state */
			if (*(int*) ((int) &d2_VisitedBuilding) == 0 && *(int*) ((int) &d2_InteriorBuilding) == 0) {
				d2_DrawPanelFrame(*(int*) ((int) &d2_CurrentWindowId), 0x70b, 0x73f);
			}
			else {
				int msg;
				unsigned char kind;

				kind = *(unsigned char*) s3.building_prototype;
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
				if (s1.v3c == 0) {
					d2_DrawPanelFrame(*(int*) ((int) &d2_CurrentWindowId), msg, 0x741);
				}
				else {
					d2_DrawPanelFrame(*(int*) ((int) &d2_CurrentWindowId), msg, 0x73f);
				}
			}

			D2_WINDOW_SCROLLBAR(
				0x270,
				0x15c,
				*(int*) ((int) &d2_CurrentWindowId),
				D2_GET_FORM_WINDOW(s1.panel_form_id, 2),
				0x5e2,
				&scroll_ids.down,
				&scroll_ids.up,
				&s5.form_text_control_id
			);
			*(short*) &CTRL(s5.form_text_control_id, 0x74) = 0x54;
			d2_SetForm(s1.panel_form_id, 3);

			if (modeFlags == 2) {
				io_AppendText((char*) (0xd0), (char*) (((int) gm_TownTable) + *(int*) (trade_building + 0x65) * 0x2f4));
			}
			else if (modeFlags == 4) {
				io_AppendText((char*) (0xcf), (char*) (((int) gm_TownTable) + *(int*) (trade_building + 0x65) * 0x2f4));
			}
			else if (
				*(int*) ((int) &sv_SelectedBuilding) != 0 && *(int*) ((int) &d2_VisitedBuilding) == 0 &&
				*(int*) ((int) &d2_InteriorBuilding) == 0
			) {
				io_AppendText((char*) (0x9a8 + *(unsigned short*) (*(int*) ((int) &sv_SelectedBuilding)) * 2));
			}
			else {
				if (s1.v3c == 0) {
					io_AppendText((char*) (0xcc));
				}
				else {
					io_AppendText((char*) (0xcd));
				}
			}

			d2_SetForm(s1.panel_form_id, 2);
			d2_ResetBuildingUiSlots();
			d2_SetOverlayAnimation(0, 0);
			d2_SetForm(s1.panel_form_id, 0);

			d2_OpenEntityQuickSlots(
				*(int*) ((int) &d2_CurrentWindowId),
				0x172,
				0x64,
				*(unsigned short*) ((int) &gm_LocalPlayerSlot),
				0x1f3c
			);
			d2_SetForm(s1.panel_form_id, 0);
			s3.option_control_id = d2_AddElementToWindow(0x261, 0xd2, 0x528, *(int*) ((int) &d2_CurrentWindowId));
			{
				int k;
				k = s3.option_control_id * 0x2ec;
				*(int*) (*(int*) ((int) &d2_Controls) + k + 0x1c0) = 3;
				*(int*) (*(int*) ((int) &d2_Controls) + k + 0x48) = 1;
			}
			s5.trade_control_id = d2_AddElementToWindow(0x261, 0x104, 0x527, *(int*) ((int) &d2_CurrentWindowId));
			s3.trade_control_offset = s5.trade_control_id * 0x2ec;
			*(int*) (*(int*) ((int) &d2_Controls) + s3.trade_control_offset + 0x1c0) = 3;
			d2_ResetUiInputAndBounds();

			do {
				/* 0x5bb193: entity gate, then the trade-row lookup for the status code */
				if ((*(int*) TRADE_SELECTED_UI_FLAGS & 0x200) == 0 &&
					gm_IsGebaeudeOpen((unsigned char*) trade_building, 0, 0) == 0) {
					if (*(short*) ((int) &gm_LocalPlayerSlot) != *(short*) (trade_building + 0x27)) {
						s1.v40 = 0;
						s1.v3c = 0;
						s1.v4c = 0;
					}
					else {
						s1.v4c = 1;
					}
				}
				else if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
					if (*(char*) s3.building_prototype == 0xa) {
						s3.is_building_kind_10 = 1;
						s1.v40 = 1;
					}
					s1.v3c = 1;
				}
				else {
					s1.v4c = 1;
				}
				if (gm_HasActiveSpecialObject(
						(char*) (((int) gm_EntitySlotTable) +
								 (int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot)) * 0x21c),
						0x299
					) != 0) {
					s1.v3c = 1;
				}
				/* 0x5bb232: push the matching selection row into slot s3.v88 */
				if (s3.market_stall_mode != 0 && *(int*) ((int) &d2_DialogButtonAction) != -1) {
					for (i = 0; i < 7; i++) {
						if (*(int*) ((int) &d2_CurrentElementId) == building_button_ids[i]) {
							s3.v88 = (int) gm_QueryEntities(0, 2, 7, 0, building_type_ids[i]);
							*(int*) ((int) &d2_DialogCloseRequested) = 1;
						}
					}
				}

				/* 0x5bb287: hand the selected packet to the matching dialog module */
				if (*(char*) s3.building_prototype == 0xa) {
					if (storage_object != 0) {
						s1.v38 = d2_BuildProduktionSlotGrid(storage_object, s1.item_filter_object);
						d2_LayoutProduktionSlotGrid(s1.panel_form_id, 1, 1, trade_building);
					}
				}
				else {
					if (storage_object != 0) {
						if (*(char*) s3.storage_prototype == 5) {
							s1.v38 = d2_SyncWareProduktionSlotGrid(trade_building, storage_object);
							d2_RefreshWorkshopInventoryGrids(s1.panel_form_id, 1, 1, trade_building);
						}
						else if (*(char*) s3.storage_prototype == 0x11) {
							s1.v38 = d2_SyncProduktionSlotGrid(trade_building, storage_object);
							d2_DrawProduktionSlotGrid(s1.panel_form_id, 1, 1, trade_building, (short*) storage_object);
						}
					}
				}

				/* 0x5bb30b: release every entity slot and the handles it owns */
				for (i = 0; i < 16; i++) {
					if (entity_slots[i].entity_ptr == 0) {
						continue;
					}
					{
						if (gm_QueryEntities(
								*(int*) (s3.original_building + 0x5d),
								2,
								1,
								*(int*) (entity_slots[i].entity_ptr + 2),
								3,
								(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot))
							) == 0 ||
							entity_slots[i].action_ptr != 0 ||
							(gm_IsWarehouse(buildingArg) != 0 &&
							 gm_CanTradeWithObject(buildingArg, entity_slots[i].entity_ptr) == 0)) {
							if (entity_slots[i].entity_control_id != -1) {
								entity_slots[i].entity_ptr = 0;
								d2_DestroyElement(entity_slots[i].entity_control_id);
								entity_slots[i].entity_control_id = -1;
								entity_slots[i].action_ptr = 0;
							}
							for (j = 0; j < 3; j++) {
								if (entity_slots[i].item_control_ids[j] != -1) {
									d2_DestroyElement(entity_slots[i].item_control_ids[j]);
									d2_RemoveElement(entity_slots[i].item_capacity_gauge_ids[j]);
									entity_slots[i].item_control_ids[j] = -1;
									entity_slots[i].item_capacity_gauge_ids[j] = -1;
								}
							}
							d2_RemoveElement(entity_slots[i].entity_gauge_id);
							entity_slots[i].entity_gauge_id = -1;
							d2_DestroyElement(entity_slots[i].entity_icon_id);
							entity_slots[i].entity_icon_id = -1;
							d2_DestroyElement(entity_slots[i].trade_route_control_id);
							entity_slots[i].trade_route_control_id = -1;
							if (entity_slots[i].child_window_id != -1) {
								d2_CloseWindow(entity_slots[i].child_window_id);
								entity_slots[i].child_window_id = -1;
							}
						}
					}
				}

				/* 0x5bb419: fill the visible slot table from the trade container */
				v20 = (int) gm_QueryEntities(
					*(int*) (s3.original_building + 0x5d),
					2,
					4,
					0x1d,
					3,
					(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot))
				);
				for (v30 = 0; v30 < 0x10; v20 = gm_NextEntityQueryMatch(), v30++) {
					if (v20 == 0) {
						break;
					}
					d2_SetForm(s1.panel_form_id, 2);
					if (gm_IsWarehouse(buildingArg) != 0) {
						if (gm_CanTradeWithObject(buildingArg, v20) == 0) {
							continue;
						}
					}
					/* an entity that already owns a slot is left where it is */
					for (i = 0; i < 16; i++) {
						if (entity_slots[i].entity_ptr != 0 &&
							*(int*) (entity_slots[i].entity_ptr + 2) == *(int*) (v20 + 2)) {
							break;
						}
					}
					if (i < 16) {
						continue;
					}
					for (v24 = 0; v24 < 16; v24++) {
						if (entity_slots[v24].entity_ptr == 0) {
							break;
						}
					}
					j = he_StartHandlungSearch(
						3,
						0,
						0xf,
						2,
						(*(unsigned short*) ((int) &gm_LocalPlayerSlot)),
						3,
						*(int*) (v20 + 2)
					);
					if (v24 >= 16) {
						continue;
					}
					if (j != 0) {
						continue;
					}
					{
						int ctrl_id;
						int icon_id;
						int route_id;
						int child_win;
						int h;

						entity_slots[v24].entity_ptr = v20;
						h = (int) (*(short*) (*(int*) ADDR_772500 + 0x1ee7a)) + 0x16;
						ctrl_id = d2_AddElementToWindow(
							0x10,
							v24 * h + 0x16,
							0x4ae + (int) (*(unsigned short*) v20),
							*(int*) ((int) &d2_CurrentWindowId)
						);
						entity_slots[v24].entity_control_id = ctrl_id;
						icon_id =
							d2_AddElementToWindow(0x18, v24 * h + 0x54, 0x5e8, *(int*) ((int) &d2_CurrentWindowId));
						entity_slots[v24].entity_icon_id = icon_id;
						route_id =
							d2_AddElementToWindow(0xac, v24 * h + 0x54, 0x5eb, *(int*) ((int) &d2_CurrentWindowId));
						entity_slots[v24].trade_route_control_id = route_id;
						CTRL(icon_id, 0x4c) = 1;
						CTRL(icon_id, 0x1c0) = 0x43;
						*(char*) &CTRL(icon_id, 0xbc) = *(char*) ((int) str_empty);
						CTRL(route_id, 0x4c) = 1;
						CTRL(route_id, 0x1c0) = 0x43;
						strcpy((char*) &CTRL(route_id, 0xbc), *(char**) TRADE_ROUTE_DEFAULT_NAME);
						d2_SetElementFont(route_id, 0x54);
						entity_slots[v24].entity_gauge_id = d2_AddWindowValueGauge(
							0x4b,
							v24 * h + 0x59,
							0x50,
							0,
							0x64,
							0x65,
							0x2a,
							*(int*) ((int) &d2_CurrentWindowId)
						);
						child_win = d2_CreateChildWindow(
							0x10,
							v24 * h + 0x26,
							0xc8,
							0x40,
							0x10,
							*(int*) ((int) &d2_CurrentWindowId)
						);
						entity_slots[v24].child_window_id = child_win;
						d2_SetElementFont(d2_Windows[child_win].id, 0x53);
						CTRL(ctrl_id, 0x4c) = 1;
					}
					i = he_StartHandlungSearch(2, 3, *(int*) (v20 + 2), 0, 0x11);
					while (i != 0) {
						memcpy((char*) (i + 0x52), &gm_CurrentYear, 14);
						*(int*) (i + 0x70) = -1;
						i = he_fn_Handlung();
					}
				}

				/* 0x5bb720: rebind each slot to the row the container returned for it */
				idx = (int) &entity_slots[0].action_ptr;
				for (i = 0x10; i != 0; i--) {
					*(int*) idx = 0;
					idx += 0xf0;
				}
				i = he_StartHandlungSearch(2, 0, 0xf, 2, (*(unsigned short*) ((int) &gm_LocalPlayerSlot)));
				if (i != 0) {
					do {
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0 &&
								*(int*) (i + 0xac) == *(int*) (entity_slots[j].entity_ptr + 2)) {
								entity_slots[j].action_ptr = i;
							}
						}
						i = he_fn_Handlung();
					} while (i != 0);
				}
				s1.has_cart_selection = 0;
				for (v30 = 0; v30 < 16; v30++) {
					/* 0x5bb798: per-slot panel refresh */
					if (entity_slots[v30].child_window_id != -1) {
						*(int*) ((int) &d2_CurrentWindowId) = entity_slots[v30].child_window_id;
						io_AppendText(str_dollar_C);
					}
					idx = entity_slots[v30].entity_ptr;
					if (idx != 0) {
						gm_CalcEntityInventoryStats(idx, (int*) &stats);
						for (j = 0; j < stats.slot_count; j++) {
							int elem = entity_slots[v30].item_control_ids[j];
							if (elem != -1) {
								if (s1.v38 != 0) {
									CTRL(elem, 0x3c) = 1;
								}
								else {
									CTRL(elem, 0x3c) = 0;
								}
							}
						}
						if ((*(char*) (idx + 0x13) & 0x20) != 0) {
							io_AppendText("$Z%s", 0xde);
						}
						if (entity_slots[v30].entity_gauge_id != -1) {
							d2_SetElementValue(
								entity_slots[v30].entity_gauge_id,
								0,
								0x64,
								(int) (*(unsigned char*) (idx + 0x12))
							);
						}
						if (entity_slots[v30].entity_icon_id != -1) {
							{
								int icon_id = entity_slots[v30].entity_icon_id;

								i = (int) (*(signed char*) (idx + 0x28)) + 0x5e8;
								if (CTRL(icon_id, 8) != i) {
									d2_SetElementImage(icon_id, i);
								}
								j = gm_CalcEscortCost(stats.load_value, (*(signed char*) (idx + 0x28)));
								io_FormatTextBuffer(
									(int) &CTRL(icon_id, 0xbc),
									(int) (*(signed char*) (idx + 0x28)) + 0xe4,
									j
								);
								if (*(int*) ((int) &d2_DialogButtonAction) != -1 &&
									*(int*) ((int) &d2_CurrentElementId) == icon_id) {
									if ((*(char*) (idx + 0x20) & 1) == 0) {
										*(signed char*) (idx + 0x28) = (((int) (*(signed char*) (idx + 0x28)) + 1) % 3);
										escort_sync_storage = *(signed char*) (idx + 0x28);
										cm_BeginPacketFieldDelta((char*) idx, *(int*) (idx + 2));
										cm_AppendCommandSyncField(1, 1, 0x28, &escort_sync_storage);
										cm_SendSetAttribute();
									}
									else {
										d2_ShowStatusBanner(*(int*) TRADE_BANNER_TEXT);
									}
								}
							}
						}
						/* 0x5bb937: item handle, selection frame and the list of owned rows */
						{
							int route_id = entity_slots[v30].trade_route_control_id;
							if (route_id != -1) {
								if (*(char*) (idx + 0x33) != 0) {
									d2_SetControlText(route_id, *(int*) TRADE_ROUTE_FLAG_SET_TEXT);
								}
								else {
									d2_SetControlText(route_id, *(int*) TRADE_ROUTE_FLAG_CLEAR_TEXT);
								}
							}
							if (*(int*) ((int) &d2_DialogButtonAction) != -1 &&
								*(int*) ((int) &d2_CurrentElementId) == route_id && (*(char*) (idx + 0x20) & 1) == 0) {
								d2_SetFormVisibility(s1.panel_form_id, 0);
								d2_RunTradeRouteEditor((char*) idx);
								d2_SetFormVisibility(s1.panel_form_id, 1);
							}
						}
						{
							if ((*(char*) (idx + 0x13) & 0x20) != 0 || (*(char*) (idx + 0x20) & 1) != 0) {
								entity_slots[v30].is_selected = 0;
								CTRL(entity_slots[v30].entity_control_id, 0x50) = 1;
							}
							else {
								CTRL(entity_slots[v30].entity_control_id, 0x50) = 0;
							}
							if (entity_slots[v30].is_selected != 0) {
								CTRL(entity_slots[v30].entity_control_id, 0x2c) = 1;
							}
							else {
								CTRL(entity_slots[v30].entity_control_id, 0x2c) = 0;
							}
						}
						gm_CalcEntityInventoryStats(idx, (int*) &stats);
						d2_SetForm(s1.panel_form_id, 2);
						{
							for (v20 = 0; v20 < stats.slot_count; v20++) {
								j = -1;
								for (i = 0; i < stats.ware_count; i++) {
									if (entity_slots[v30].item_control_ids[v20] != -1 && stats.ware[i] != 0 &&
										(int) stats.ware[i] + 0xdf ==
											CTRL(entity_slots[v30].item_control_ids[v20], 8)) {
										j = i;
										break;
									}
								}
								if (j == -1) {
									if (entity_slots[v30].item_control_ids[v20] != -1) {
										d2_DestroyElement(entity_slots[v30].item_control_ids[v20]);
										if (entity_slots[v30].item_capacity_gauge_ids[v20] != -1) {
											d2_RemoveElement(entity_slots[v30].item_capacity_gauge_ids[v20]);
										}
										entity_slots[v30].item_control_ids[v20] = -1;
										entity_slots[v30].item_capacity_gauge_ids[v20] = -1;
									}
								}
							}
						}
						/* 0x5bbaed: draw the row list of this slot */
						for (v24 = 0; v24 < stats.ware_count; v24++) {
							if (stats.ware[v24] == 0) {
								continue;
							}
							for (v20 = 0; v20 < stats.slot_count; v20++) {
								if (entity_slots[v30].item_control_ids[v20] != -1 &&
									CTRL(entity_slots[v30].item_control_ids[v20], 8) == (int) stats.ware[v24] + 0xdf) {
									int* qty_ptr;
									int rem;

									i = entity_slots[v30].item_control_ids[v20];
									j = d2_GetControlValue(i);
									if (j > 0) {
										s1.has_cart_selection = 1;
									}
									qty_ptr = &stats.quantity[v24];
									row_qty = stats.capacity[v24];
									d2_SetElementValue(i, 0, *qty_ptr, j);
									rem = qty_ptr != 0 ? *qty_ptr : 0;
									rem -= j;
									d2_SetElementValue(entity_slots[v30].item_capacity_gauge_ids[v20], 0, row_qty, rem);
									{
										CTRL(i, 0x1c0) = 0x22;
										CTRL(i, 0x1cc) = -1;
										CTRL(i, 0x1d0) = 0;
										CTRL(i, 0x5c) = 1;
									}
									sprintf(
										(char*) &CTRL(i, 0xbc),
										(const char*) TRADE_ITEM_FORMAT,
										*(int*) (TRADE_ITEM_NAMES + (int) stats.ware[v24] * 8),
										rem,
										*(int*) TRADE_ITEM_SUFFIX
									);
									break;
								}
							}
							if (v20 < stats.slot_count) {
								continue;
							}
							for (i = 0; i < stats.slot_count; i++) {
								if (entity_slots[v30].item_control_ids[i] == -1) {
									int cap;
									int y;

									cap = gm_GetStorageSlotCapacity(stats.storage_kind, stats.ware[v24]);
									j = (&item_x_offsets[0])
										[3 * ((int) (*(unsigned short*) entity_slots[v30].entity_ptr) - 0x134) + i];
									j -= d2_Windows[*(int*) ((int) &d2_CurrentWindowId)].x;
									j += *(short*) &CTRL(entity_slots[v30].entity_control_id, 0x10);
									y = ((int) (*(short*) (*(int*) ADDR_772500 + 0x1ee7a)) + 0x16) * v30 + 0x1e;
									entity_slots[v30].item_capacity_gauge_ids[i] = d2_AddWindowValueGauge(
										j - 8,
										y - 5,
										0x2f,
										0,
										cap,
										0x6a,
										0x2d,
										*(int*) ((int) &d2_CurrentWindowId)
									);
									{
										int d;
										d = d2_AddWindowField(
											j,
											y,
											(int) stats.ware[v24] + 0xdf,
											0x8a,
											*(int*) ((int) &d2_CurrentWindowId)
										);
										entity_slots[v30].item_control_ids[i] = d;
										d2_SetElementFont(d, 0x54);
									}
									break;
								}
							}
						}
					}
				}

				/* 0x5bbdd5: keep the row selection cursor in sync with the open container */
				if (*(int*) ADDR_6ABB00 != -1) {
					if (s1.v38 == 0) {
						s3.has_active_item_slots = d2_UpdateActiveItemSlots();
						i = d2_GetControlValue(s3.option_control_id);
						if (s3.previous_option_value != i) {
							if (i != 0) {
								d2_SetSlotVisibility(d2_Windows[*(int*) ADDR_6ABB00].id, 1);
								d2_SetForm(s1.panel_form_id, 2);
								d2_SetSlotVisibility(d2_Windows[*(int*) ((int) &d2_CurrentWindowId)].id, 0);
							}
							else {
								d2_SetSlotVisibility(d2_Windows[*(int*) ADDR_6ABB00].id, 0);
								d2_SetForm(s1.panel_form_id, 2);
								d2_SetSlotVisibility(d2_Windows[*(int*) ((int) &d2_CurrentWindowId)].id, 1);
							}
						}
						s3.previous_option_value = i;
					}
					else {
						d2_UpdateActiveItemSlots();
					}
				}
				/* 0x5bbeb7: mark the open container row in the item table */
				j = 0;
				i = 0;
				for (idx = 0; idx < 16; idx++) {
					if (entity_slots[idx].entity_ptr == 0 || entity_slots[idx].is_selected == 0) {
						continue;
					}
					if (*(unsigned char*) (entity_slots[idx].entity_ptr + 0x12) < 0x64) {
						j = 1;
					}
					i++;
				}
				if (i != 0) {
					{
						CTRL(s3.destination_button_id, 0x3c) = 0;
						CTRL(s3.destination_button_id, 0x50) = 0;
					}
					if (s1.sell_button_id != -1) {
						{
							CTRL(s1.sell_button_id, 0x3c) = 0;
							CTRL(s1.sell_button_id, 0x50) = 0;
						}
					}
					if (s3.cart_management_mode != 0) {
						/* the native body also stores through a -1 row here */
						if (j == 0 || s1.repair_button_id == -1) {
							CTRL(s1.repair_button_id, 0x3c) = 1;
							CTRL(s1.repair_button_id, 0x50) = 1;
						}
						else {
							CTRL(s1.repair_button_id, 0x3c) = 0;
							CTRL(s1.repair_button_id, 0x50) = 0;
						}
					}
				}
				else {
					{
						CTRL(s3.destination_button_id, 0x3c) = 1;
						CTRL(s3.destination_button_id, 0x50) = 1;
					}
					if (s3.cart_management_mode != 0) {
						if (s1.sell_button_id != -1) {
							{
								CTRL(s1.sell_button_id, 0x3c) = 1;
								CTRL(s1.sell_button_id, 0x50) = 1;
							}
						}
						if (s1.repair_button_id != -1) {
							{
								CTRL(s1.repair_button_id, 0x3c) = 1;
								CTRL(s1.repair_button_id, 0x50) = 1;
							}
						}
					}
				}
				if (s1.v38 == 0 && s3.has_active_item_slots == 0) {
					ResetDisplayCounters();
				}
				if (s1.has_cart_selection != 0) {
					/* 0x5bbff0: refresh the three owned-row handles of every filled slot */
					for (v10 = 0; v10 < 16; v10++) {
						if (entity_slots[v10].entity_ptr != 0) {
							for (j = 0; j < 3; j++) {
								if (entity_slots[v10].item_capacity_gauge_ids[j] != -1) {
									i = entity_slots[v10].item_control_ids[j];
									((int (*)(int, int)) d2_AddDisplayCounter)(CTRL(i, 8), d2_GetControlValue(i));
								}
							}
						}
					}
				}

				/* 0x5bc052: tear the display counters down before the panel reloads */
				if (*(int*) ((int) &io_RightButtonReleased) != 0) {
					if (CountDisplayCounters() != 0) {
						d2_ResetSelectedControl();
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0) {
								for (i = 0; i < 3; i++) {
									if (entity_slots[j].item_control_ids[i] != -1) {
										d2_SetElementValue(entity_slots[j].item_control_ids[i], 0, 0, 0);
									}
								}
							}
						}
						for (idx = ADDR_7796F0; idx < ADDR_7798B0; idx += 0x38) {
							if (*(int*) idx != -1) {
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
						}
						for (idx = ADDR_778DB0; idx < ADDR_779130; idx += 0x38) {
							if (*(int*) idx != -1) {
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
						}
						for (idx = ((int) d2_InventoryItemButtons); idx < ((int) &d2_ScrollbarDownButtonId); idx += 8) {
							if (*(int*) (idx + 4) != 0) {
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
						}
						s1.has_cart_selection = 0;
						s1.v38 = 0;
						s3.has_active_item_slots = 0;
						ResetDisplayCounters();
					}
					else {
						/* 0x5bc131: the panel's own row, or the pending dialog refresh */
						i = s3.option_control_id;
						if (d2_GetControlValue(i) != 0) {
							d2_SetElementValue(i, 0);
							s3.previous_option_value = 0;
						}
						else if (d2_CanCloseWindowDuringTutorial() == 1) {
							*(int*) ((int) &d2_DialogCloseRequested) = 1;
							if (s3.v88 == 0 && *(int*) ((int) &d2_SelectedBuilding) == 0) {
								d3_EndCameraAndUiMode();
							}
						}
					}
				}

				if (*(int*) ((int) &d2_DialogButtonAction) != -1 && s1.has_cart_selection == 0) {
					if (s1.v38 != 0) {
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0 &&
								entity_slots[j].entity_control_id == *(int*) ((int) &d2_CurrentElementId)) {
								if ((*(char*) (entity_slots[j].entity_ptr + 0x20) & 1) != 0) {
									d2_ShowStatusBanner(*(int*) TRADE_BANNER_TEXT);
								}
								else {
									entity_slots[j].is_selected = 1;
									idx = entity_slots[j].entity_ptr;
									if (idx != 0) {
										if (s1.v3c == 0 && s1.v4c == 0) {
											io_FormatTextBuffer(
												(int) buffers.first_status_buffer,
												0xee,
												trade_building
											);
											d2_ShowStatusBanner((int) buffers.first_status_buffer);
										}
										else {
											idx = (int) gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
											d2_ResetSelectedControl();
											if (gm_RandomFloat01() < 0.25f) {
												ob_TransportFromLager(
													*(int*) (idx + 2),
													storage_object,
													trade_building,
													s1.v3c,
													0,
													s1.production_bonus,
													trade_town_index,
													modeFlags
												);
											}
											else {
												ob_TransportFromLager(
													*(int*) (idx + 2),
													storage_object,
													trade_building,
													s1.v3c,
													0,
													1.0f,
													trade_town_index,
													modeFlags
												);
											}
										}
									}
								}
								break;
							}
						}
					}
					else {
						/* 0x5bc3fa: without a container the slot flags are only toggled */
						if (s3.has_active_item_slots != 0) {
							goto l_5bc453;
						}
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0 &&
								*(int*) ((int) &d2_CurrentElementId) == entity_slots[j].entity_control_id) {
								if ((*(char*) (entity_slots[j].entity_ptr + 0x20) & 1) != 0) {
									d2_ShowStatusBanner(*(int*) TRADE_BANNER_TEXT);
								}
								else {
									entity_slots[j].is_selected = entity_slots[j].is_selected == 0;
								}
							}
						}
					}
				}
				else {
				l_5bc453:
					/* 0x5bc453: the row id of the selection against the shared row tables */
					j = s3.has_active_item_slots;
					idx = ((int*) ADDR_1038148)[s1.panel_form_id * 0xab];
					if (*(int*) ((int) &d2_HoveredWindow) == idx && j != 0 &&
						*(int*) ((int) &io_LeftButtonClicked) != 0) {
						if (s1.v4c != 0) {
							/* 0x5bc494: every trade entry of the current row */
							for (i = ((int) d2_InventoryItemButtons); i < ((int) &d2_ScrollbarDownButtonId); i += 8) {
								int slot;

								if (*(int*) (i + 4) == 0) {
									continue;
								}
								slot = (*(unsigned short*) *(int*) (i + 4));
								idx = 1;
								j = d2_GetControlValue(*(int*) i);
								if (j == 0) {
									continue;
								}
								if (s1.v40 != 0) {
									if (s3.is_building_kind_10 != 0) {
										s3.storage_sale_price = gm_GetSeasonPrice(slot, trade_town_index) * 0.9;
									}
									else {
										s3.storage_sale_price = gm_GetSeasonPrice(slot, trade_town_index) *
																*(float*) (trade_building + 0x49);
									}
								}
								else {
									s3.storage_sale_price = 0.0f;
								}
								if (s1.item_filter_object != 0 &&
									gm_QueryEntities(*(int*) (s1.item_filter_object + 0x14), 1, 0, slot) == 0) {
									idx = 0;
								}
								j = gm_eval_SlotVoll(storage_object, slot, j);
								if (idx == 0 || j == 0) {
									continue;
								}
								cm_SendSellObjekt(
									*(int*) (storage_object + 2),
									*(int*) (*(int*) ADDR_775318 + 4),
									slot,
									j,
									trade_town_index,
									(s3.storage_sale_price)
								);
								d2_SetElementValue(*(int*) i, 0, 0x64, 0);
							}
						}
						else {
							/* 0x5bc5a2: no trade entry, refresh the pick slot text */
							io_FormatTextBuffer((int) (dialog_workspace + 0x348), 0xef);
							d2_ShowModalMessageBox((int) (dialog_workspace + 0x348), 0x100);
						}
					}
					else if (
						*(int*) ((int) &d2_HoveredWindow) == *(int*) ADDR_6ABB00 &&
						*(int*) ((int) &io_LeftButtonClicked) != 0 && s3.has_active_item_slots == 0 && s1.v38 != 0
					) {
						if (s1.v3c == 0 && s1.v4c == 0) {
							io_FormatTextBuffer((int) buffers.second_status_buffer, 0xee, trade_building);
							d2_ShowStatusBanner((int) buffers.second_status_buffer);
						}
						else {
							d2_ResetSelectedControl();
							if (gm_RandomFloat01() < 0.25f) {
								ob_TransportFromLager(
									*(int*) (*(int*) ADDR_775318 + 4),
									storage_object,
									trade_building,
									s1.v3c,
									(int) gm_EntitySlotTable +
										(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot)) * 0x21c,
									s1.production_bonus,
									trade_town_index,
									modeFlags
								);
							}
							else {
								ob_TransportFromLager(
									*(int*) (*(int*) ADDR_775318 + 4),
									storage_object,
									trade_building,
									s1.v3c,
									(int) gm_EntitySlotTable +
										(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot)) * 0x21c,
									1.0f,
									trade_town_index,
									modeFlags
								);
							}
							for (idx = ((int) d2_InventoryItemButtons); idx < ((int) &d2_ScrollbarDownButtonId);
								 idx += 8) {
								if (*(int*) (idx + 4) == 0) {
									continue;
								}
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
							io_ClearInputState();
						}
					}
					else if (
						*(int*) ((int) &d2_DialogButtonAction) != -1 && s3.has_active_item_slots != 0 &&
						*(int*) ((int) &io_LeftButtonPressed) != 0
					) {
						/* 0x5bc700: bind the current row to its slot and lay its rows out */
						v20 = 0;
						for (i = 0; i < 16; i++) {
							if (entity_slots[i].entity_ptr != 0 &&
								entity_slots[i].entity_control_id == *(int*) ((int) &d2_CurrentElementId)) {
								if ((*(char*) (entity_slots[i].entity_ptr + 0x20) & 1) != 0) {
									d2_ShowStatusBanner(*(int*) TRADE_BANNER_TEXT);
								}
								else {
									entity_slots[i].is_selected = 1;
									v20 = entity_slots[i].entity_ptr;
								}
								break;
							}
						}
						for (idx = 0; v20 != 0 && idx < 6; idx++) {
							int slot;

							h = gm_QueryEntities(*(int*) (v20 + 0x14), 1, 0, 0x1dd);
							if ((int) d2_InventoryItemButtons[idx].item == 0) {
								continue;
							}
							slot = (*(unsigned short*) (int) d2_InventoryItemButtons[idx].item);
							j = d2_GetControlValue(d2_InventoryItemButtons[idx].btn);
							if (j == 0) {
								continue;
							}
							if (s1.v40 != 0) {
								if (s3.is_building_kind_10 != 0) {
									s3.v84 = gm_GetSeasonPrice(slot, trade_town_index) * 0.9;
								}
								else {
									s3.v84 =
										gm_GetSeasonPrice(slot, trade_town_index) * *(float*) (trade_building + 0x49);
								}
							}
							else {
								s3.v84 = 0.0f;
							}
							j = gm_eval_SlotVoll((int) h, slot, j);
							if (j == 0) {
								continue;
							}
							cm_SendSellObjekt(
								h->entity_id.s32,
								*(int*) (*(int*) ADDR_775318 + 4),
								slot,
								j,
								trade_town_index,
								(s3.v84)
							);
							d2_SetElementValue(d2_InventoryItemButtons[idx].btn, 0, 0x64, 0);
						}
					}
				}
			l_5bc1d7:
				/* 0x5bc1d7: the selection table decides between layout and overlay */
				if (*(int*) ((int) &d2_HoveredWindow) != ((int*) ADDR_1038148)[s1.panel_form_id * 0xab] ||
					s1.has_cart_selection == 0 || *(int*) ((int) &io_LeftButtonPressed) == 0) {
					goto l_5bcb2a;
				}
				if (s1.v40 == 0 && s1.v4c == 0) {
					goto l_5bcacf;
				}
				s3.sale_multiplier = 1.0f;
				if (gm_RandomFloat01() < 0.25f) {
					s3.sale_multiplier = s1.production_bonus;
				}
				rp = (int) entity_slots;
				for (v1c = 0x10; v1c != 0; v1c--, rp += 0xf0) {
					idx = *(int*) rp;
					if (idx == 0 || (*(char*) (idx + 0x20) & 1) != 0) {
						continue;
					}
					s3.v98 = (int) gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
					v20 = (int) (((TRADE_INVENTORY_ENTITY_SLOT*) rp)->item_control_ids);
					for (v24 = 3; v24 != 0; v24--, v20 += 4) {
						j = *(int*) v20;
						if (j == -1) {
							continue;
						}
						idx = 1;
						slot_value = CTRL(j, 8) - 0xdf;
						if (s1.v40 != 0) {
							if (s3.is_building_kind_10 != 0) {
								unit_price = (int) (gm_GetSeasonPrice(slot_value, trade_town_index) * 0.9);
							}
							else {
								unit_price = (int) (gm_GetSeasonPrice(slot_value, trade_town_index) *
													*(float*) (trade_building + 0x49));
							}
							if (modeFlags == 2 || modeFlags == 4) {
								unit_price =
									(int) gm_GetSeasonPrice(slot_value, (*(unsigned char*) (trade_building + 0x65)));
							}
						}
						else {
							unit_price = 0;
						}
						if (s1.item_filter_object != 0 &&
							gm_QueryEntities(*(int*) (s1.item_filter_object + 0x14), 1, 0, slot_value) == 0) {
							idx = 0;
						}
						j = d2_GetControlValue(*(int*) v20);
						if (idx != 0) {
							if (j > 0) {
								sold = gm_eval_SlotVoll(storage_object, slot_value, j);
								v28_fl = (float) (sold * unit_price);
								j = gm_ConvertUnitsToAmount(1, *(unsigned char*) &gm_ActiveTownIndex);
								if ((int) (v28_fl * s3.sale_multiplier - v28_fl) < j) {
									s3.sale_multiplier = 1.0f;
								}
								if (s3.market_stall_mode != 0) {
									if (d2_DispatchTutorialEvent(0x28, trade_building, 0, slot_value) == 0) {
										continue;
									}
									d2_DispatchTutorialInput(0x28, (char*) trade_building, 0, slot_value);
								}
								else if (s3.cart_management_mode != 0) {
									if (d2_DispatchTutorialEvent(0x26, trade_building, 0, slot_value) == 0) {
										continue;
									}
									d2_DispatchTutorialInput(0x26, (char*) trade_building, 0, slot_value);
								}
								if (sold > 0) {
									cm_SendSellObjekt(
										*(int*) (storage_object + 2),
										*(int*) (s3.v98 + 2),
										slot_value,
										sold,
										trade_town_index,
										((float) unit_price * s3.sale_multiplier)
									);
								}
								if (s3.sale_multiplier != 1.0 && sold > 0) {
									io_FormatTextBuffer(
										(int) (dialog_workspace + 0x248),
										0xed,
										(int) (v28_fl * s3.sale_multiplier - v28_fl)
									);
									d2_ShowStatusBanner((int) (dialog_workspace + 0x248));
									sb_PlayVoice(0, (int) ADDR_68AED0, 1, 0x3f, 0x7f, 0, 0);
								}
								if (sold > 0) {
									d2_SetElementValue(*(int*) v20, 0, 0x64, 0);
								}
								continue;
							}
						}
						else if (j > 0) {
							io_FormatTextBuffer(
								(int) (dialog_workspace + 0x248),
								0xeb,
								slot_value + slot_value + 0x9a8
							);
							d2_ShowModalMessageBox((int) (dialog_workspace + 0x248), 0x100);
						}
					}
				}
			l_5bcacf:
				ResetDisplayCounters();
				for (idx = ADDR_7796F0; idx < ADDR_7798B0; idx += 0x38) {
					if (*(int*) idx != -1) {
						d2_SetElementValue(*(int*) idx, 0, 0, 0);
					}
				}
				for (idx = ADDR_778DB0; idx < ADDR_779130; idx += 0x38) {
					if (*(int*) idx != -1) {
						d2_SetElementValue(*(int*) idx, 0, 0, 0);
					}
				}
				io_ClearInputState();
				goto l_5bcd16;

			l_5bcb2a:
				if (*(int*) ((int) &d2_HoveredWindow) == *(int*) ADDR_6ABB00 &&
					*(int*) ((int) &io_LeftButtonPressed) != 0 && s3.has_active_item_slots == 0 &&
					s1.has_cart_selection != 0 && (s1.v40 != 0 || s1.v4c != 0)) {
					/* 0x5bcb2a: the second overlay pass over the same selection row */
					row_a = (int) entity_slots;
					for (v28_i = 0x10; v28_i != 0; v28_i--, row_a += 0xf0) {
						idx = *(int*) row_a;
						if (idx == 0 || (*(char*) (idx + 0x20) & 1) != 0) {
							continue;
						}
						h = gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
						sp = row_a + 0xd8;
						for (v1c = 3; v1c != 0; v1c--, sp += 4) {
							j = *(int*) sp;
							if (j == -1) {
								continue;
							}
							slot_value = CTRL(j, 8) - 0xdf;
							idx = 1;
							if (s1.item_filter_object != 0 &&
								gm_QueryEntities(*(int*) (s1.item_filter_object + 0x14), 1, 0, slot_value) == 0) {
								idx = 0;
							}
							i = d2_GetControlValue(j);
							if (idx == 0 || i <= 0) {
								continue;
							}
							i = gm_CheckInventoryCapacity(
								(char*) (((int) gm_EntitySlotTable) +
										 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
								slot_value,
								i
							);
							if (i <= 0) {
								continue;
							}
							cm_SendSellObjekt(
								*(int*) (((int) (gm_EntitySlotTable + 4)) +
										 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
								h->entity_id.s32,
								slot_value,
								i,
								trade_town_index,
								0
							);
							d2_SetElementValue(j, 0, 0x64, 0);
						}
					}
					ResetDisplayCounters();
					for (idx = ADDR_7796F0; idx < ADDR_7798B0; idx += 0x38) {
						if (*(int*) idx != -1) {
							d2_SetElementValue(*(int*) idx, 0, 0, 0);
						}
					}
					for (idx = ADDR_778DB0; idx < ADDR_779130; idx += 0x38) {
						if (*(int*) idx != -1) {
							d2_SetElementValue(*(int*) idx, 0, 0, 0);
						}
					}
					io_ClearInputState();
				}

			l_5bcd16:
				/* 0x5bcd16: the selection flags of the panel row */
				if (s5.trade_control_id != -1) {
					if (s1.has_cart_selection == 0) {
						if (s1.v38 == 0) {
							goto l_dis;
						}
						if (s3.is_building_kind_10 != 0) {
							goto l_dis;
						}
						if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
							goto l_dis;
						}
					}
					else {
						if (s1.v38 == 0) {
							;
						}
						else {
							goto l_dis;
						}
					}
					*(int*) (*(int*) ((int) &d2_Controls) + s3.trade_control_offset + 0x4c) = 1;
					*(int*) (*(int*) ((int) &d2_Controls) + s3.trade_control_offset + 0x50) = 0;
					*(int*) (*(int*) ((int) &d2_Controls) + s3.trade_control_offset + 0x1c0) = 3;
					goto l_done;
				l_dis:
					*(int*) (*(int*) ((int) &d2_Controls) + s3.trade_control_offset + 0x4c) = 0;
					*(int*) (*(int*) ((int) &d2_Controls) + s3.trade_control_offset + 0x50) = 1;
				l_done:;
				}

				/* 0x5bcd9a: the dialog status of the current trade row */
				switch (*(int*) ((int) &d2_DialogButtonAction)) {
				case 0x527:
					if (d2_ShowModalMessageBox(*(int*) ADDR_14A5704, 0x101) != 0) {
						if (s1.v38 != 0) {
							if (s1.v40 == 0) {
								/* 0x5bcdeb: the owner rows of the two 0x38-stride tables */
								for (idx = ADDR_7796F0; idx < ADDR_7798B0; idx += 0x38) {
									if (*(int*) idx == -1) {
										continue;
									}
									j = d2_GetControlValue(*(int*) idx);
									if (j > 0) {
										cm_SendSellObjekt(
											-1,
											*(int*) (storage_object + 2),
											*(int*) (idx - 0x10),
											j,
											(gm_ActiveTownIndex),
											0
										);
										d2_SetElementValue(*(int*) idx, 0, *(int*) (idx + 0x20), 0);
									}
									else if (j < 0) {
										cm_RequestClearLagerslot(*(int*) (storage_object + 2), *(int*) (idx - 0x10));
									}
								}
								for (idx = ADDR_778DB0; idx < ADDR_779130; idx += 0x38) {
									if (*(int*) idx == -1) {
										continue;
									}
									j = d2_GetControlValue(*(int*) idx);
									if (j > 0) {
										cm_SendSellObjekt(
											-1,
											*(int*) (storage_object + 2),
											*(int*) (idx - 0x10),
											j,
											(gm_ActiveTownIndex),
											0
										);
										d2_SetElementValue(*(int*) idx, 0, *(int*) (idx + 0x20), 0);
									}
									else if (j < 0) {
										cm_RequestClearLagerslot(*(int*) (storage_object + 2), *(int*) (idx - 0x10));
									}
								}
							}
						}
						else if (s1.has_cart_selection != 0) {
							/* 0x5bceb8: the three owned rows of every filled slot */
							v24 = 0;
							row_b = (int) entity_slots;
							do {
								idx = *(int*) row_b;
								if (idx != 0) {
									h = gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
									sp = row_b + 0xd8;
									for (v1c = 3; v1c != 0; v1c--, sp += 4) {
										j = *(int*) sp;
										if (j == -1) {
											continue;
										}
										slot_value = CTRL(j, 8) - 0xdf;
										i = d2_GetControlValue(j);
										if (i <= 0) {
											continue;
										}
										cm_SendSellObjekt(-1, h->entity_id.s32, slot_value, i, (gm_ActiveTownIndex), 0);
										d2_SetElementValue(j, 0, stats.quantity[v24], 0);
									}
								}
								v24++;
								row_b += 0xf0;
							} while (v24 < 0x10);
						}
					}
					break;
				case 0:
				l_5bcf9f:
					/* 0x5bcf9f: the row record of the transport dialog */
					if (*(int*) ((int) &d2_CurrentElementId) == s3.destination_button_id) {
						memset(dialog_workspace, 0, 0x50);
						*(int*) (dialog_workspace + 4) = 0x400;
						*(int*) (dialog_workspace + 0x10) = 0;
						*(int*) (dialog_workspace + 0xc) = 0x40000001;
						*(int*) (dialog_workspace + 8) = 0xf07d7fb0;
						d2_SetFormVisibility(s1.panel_form_id, 0);
						j = 0;
						for (i = 0; i < 16; i++) {
							if (entity_slots[i].entity_ptr != 0 && entity_slots[i].is_selected != 0) {
								((int*) buffers.selected_entity_list)[j] = entity_slots[i].entity_ptr;
								j++;
							}
						}
						io_FormatTextBuffer((int) (dialog_workspace + 0x148), 0xce, j, 0xc10);
						idx = d2_RunCityScrollMapDialog(
							0x11,
							(int) dialog_workspace,
							(int) (dialog_workspace + 0x148),
							0,
							0
						);
						if (idx != 0 && idx != buildingArg) {
							v10 = 0;
							if (gm_CheckEntityType(idx) == 0 && gm_CheckEntityType(buildingArg) == 0) {
								/* 0x5bd0a1: sum the row heights of every slot for this dialog */
								for (v1c = 0; v1c < 16; v1c++) {
									if (entity_slots[v1c].entity_ptr == 0 || entity_slots[v1c].is_selected == 0) {
										continue;
									}
									if (*(char*) idx == 0x47 && *(short*) entity_slots[v1c].entity_ptr != 0x136) {
										io_FormatTextBuffer((int) (dialog_workspace + 0x148), 0xe9);
										d2_ShowModalMessageBox((int) (dialog_workspace + 0x148), 0x100);
										continue;
									}
									if (*(int*) ((int) &d2_VisitedBuilding) != 0 ||
										*(int*) ((int) &d2_InteriorBuilding) != 0) {
										i = (*(unsigned char*) (*(int*) ((int) &d2_VisitedBuilding) != 0
																	? *(int*) ((int) &d2_VisitedBuilding)
																	: *(int*) ((int) &d2_InteriorBuilding)));
										i = *(int*) ((int) &g_entity_type_table) + i * 0x24d;
										if (*(char*) i == 0x1e || *(char*) i == 0x1d) {
											goto l_5bd135;
										}
									}
									d3snd_PlayWorkerOrderVoice();
								l_5bd135:
									cm_CompleteAction0x0f(entity_slots[v1c].entity_ptr);
									v10 += cm_DispatchCartTransfer(
										(*(unsigned short*) ((int) &gm_LocalPlayerSlot)),
										entity_slots[v1c].entity_ptr,
										buildingArg,
										idx
									);
								}
							}
							else {
								/* 0x5bd177: the same sum over a non-dialog entity list */
								for (j = 0; j < 16; j++) {
									if (entity_slots[j].entity_ptr == 0 || entity_slots[j].is_selected == 0) {
										continue;
									}
									if (*(char*) idx == 0x47 && *(short*) entity_slots[j].entity_ptr != 0x136) {
										io_FormatTextBuffer((int) (dialog_workspace + 0x148), 0xe9);
										d2_ShowModalMessageBox((int) (dialog_workspace + 0x148), 0x100);
										continue;
									}
									if (*(int*) ((int) &d2_VisitedBuilding) != 0 ||
										*(int*) ((int) &d2_InteriorBuilding) != 0) {
										i = (*(unsigned char*) (*(int*) ((int) &d2_VisitedBuilding) != 0
																	? *(int*) ((int) &d2_VisitedBuilding)
																	: *(int*) ((int) &d2_InteriorBuilding)));
										i = *(int*) ((int) &g_entity_type_table) + i * 0x24d;
										if (*(char*) i == 0x1e || *(char*) i == 0x1d) {
											goto l_5bd207;
										}
									}
									d3snd_PlayWorkerOrderVoice();
								l_5bd207:
									cm_CompleteAction0x0f(entity_slots[j].entity_ptr);
									v10 += cm_DispatchCartTransfer(
										(*(unsigned short*) ((int) &gm_LocalPlayerSlot)),
										entity_slots[j].entity_ptr,
										buildingArg,
										idx
									);
								}
							}

							if (v10 > 0) {
								io_FormatTextBuffer((int) (dialog_workspace + 0x148), 0xe3, v10);
								d2_ShowStatusBanner((int) (dialog_workspace + 0x148));
							}
						}
						d2_SetFormVisibility(s1.panel_form_id, 1);
					}
					/* 0x5bd27c: the selected row, routed by the dialog that owns it */
					else if (
						*(int*) ((int) &d2_CurrentElementId) == s1.repair_button_id &&
						(*(unsigned char*) ((int) &gm_ClientModeFlags) & 0x80) == 0
					) {
						/* 0x5bd295: weighted height of every filled slot */
						int max_loss = 0;

						v24 = 0;
						v20 = 0;
						e = entity_slots;
						v1c = 0x10;
						do {
							int ent = e->entity_ptr;
							if (ent != 0 && e->is_selected != 0) {
								repair_price =
									eval_ObjektPreis2Credits(*(unsigned short*) ent, 0x64) * *(float*) ADDR_665EE8;
								s3.v98 = 0x64 - *(unsigned char*) (ent + 0x12);
								if (s3.v98 > max_loss) {
									max_loss = s3.v98;
								}
								v20 = (int) (s3.v98 * repair_price + v20);
								v24++;
							}
							e++;
						} while (--v1c != 0);
						if (v24 != 0) {
							/* 0x5bd32c: the 0x7f4c00 box record and its text */
							memcpy(&panel.repair_time_start, &gm_CurrentYear, 14);
							gm_AddTime((int) &panel.repair_time_start, 0, max_loss * 4, 0);
							gm_PackGameTime((int) &panel.repair_time_start, (int) &panel.packed_repair_time);
							io_FormatTextBuffer(
								(int) (dialog_workspace + 0x348),
								0xdd,
								v20,
								v24,
								(int) ((signed char*) &panel.packed_repair_time)[0],
								(int) ((signed char*) &panel.packed_repair_time)[1],
								(int) *(short*) ((char*) &panel.packed_repair_time + 2)
							);
							if (d2_ShowModalMessageBox((int) (dialog_workspace + 0x348), 0x101) != 0 &&
								gm_CheckEntityStock(
									((int) gm_EntitySlotTable + *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
									v20,
									gm_ActiveTownIndex
								) != 0) {
								cm_RequestMoveCredits(
									-1,
									*(int*) (((int) (gm_EntitySlotTable + 4)) +
											 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
									trade_town_index,
									v20
								);
								/* 0x5bd440: one 0x500bb0 row box per filled slot */
								e = entity_slots;
								v1c = 0x10;
								do {
									idx = e->entity_ptr;
									if (idx != 0 && e->is_selected != 0) {
										memset(dialog_workspace + 0x50, 0, 0xf8);
										dialog_workspace[0x54] = 0x10;
										dialog_workspace[0x86] = 1;
										*(int*) (dialog_workspace + 0x58) =
											*(int*) (((int) (gm_EntitySlotTable + 4)) +
													 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c);
										*(int*) (dialog_workspace + 0x5c) = *(int*) ((char*) buildingArg + 1);
										memcpy(dialog_workspace + 0x78, &gm_CurrentYear, 14);
										gm_AddTime((int) (dialog_workspace + 0x78), 0, 0, 0xa);
										*(int*) (dialog_workspace + 0xa8) = *(int*) (idx + 2);
										*(int*) (dialog_workspace + 0xb4) = 4;
										*(int*) (dialog_workspace + 0xd4) = 1;
										*(int*) (dialog_workspace + 0xac) = 0x64 - *(unsigned char*) (idx + 0x12);
										cm_SendCopyEntityData((int) (dialog_workspace + 0x50));
									}
									e++;
								} while (--v1c != 0);
							}
						}
					}
					else if (
						*(int*) ((int) &d2_CurrentElementId) == s3.new_cart_button_id &&
						(*(unsigned char*) ((int) &gm_ClientModeFlags) & 0x80) == 0
					) {
						/* 0x5bd550: the slot list of the owning dialog is redrawn */
						d2_SetFormVisibility(s1.panel_form_id, 0);
						d2_ShowNewCartDialog(trade_building);
						d2_SetFormVisibility(s1.panel_form_id, 1);
						if (s3.storage_prototype != 0) {
							if (*(unsigned char*) s3.storage_prototype == 5) {
								s1.v38 = d2_SyncWareProduktionSlotGrid(trade_building, storage_object);
								d2_RefreshWorkshopInventoryGrids(s1.panel_form_id, 1, 1, trade_building);
							}
							else if (*(unsigned char*) s3.storage_prototype == 0x11) {
								s1.v38 = d2_SyncProduktionSlotGrid(trade_building, storage_object);
								d2_DrawProduktionSlotGrid(
									s1.panel_form_id,
									1,
									1,
									trade_building,
									(short*) storage_object
								);
							}
						}
					}
					else if (
						*(int*) ((int) &d2_CurrentElementId) == s1.sell_button_id &&
						(*(unsigned char*) ((int) &gm_ClientModeFlags) & 0x80) == 0
					) {
						/* 0x5bd5e7: every filled slot of the panel as a pointer list */
						i = 0;
						for (j = 0; j < 16; j++) {
							if (i >= 0x20) {
								break;
							}
							if (entity_slots[j].entity_ptr != 0 && entity_slots[j].is_selected != 0) {
								((int*) (dialog_workspace + 0x448))[i] = entity_slots[j].entity_ptr;
								i++;
							}
						}
						d2_SellObjectsDialog(i, (int) (dialog_workspace + 0x448));
					}
				}

				/* 0x5bd632: release the dialog selection and hand the panel back */
				if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
					if (s1.repair_button_id != -1) {
						d2_SetSlotVisibility(s1.repair_button_id, 0);
					}
					if (s3.new_cart_button_id != -1) {
						d2_SetSlotVisibility(s3.new_cart_button_id, 0);
					}
					if (s1.sell_button_id != -1) {
						d2_SetSlotVisibility(s1.sell_button_id, 0);
					}
				}
				if (d2_GetControlValue(s3.option_control_id) != 0) {
					d2_SetSlotVisibility(d2_Windows[*(int*) ADDR_6ABB00].id, 1);
					d2_SetForm(s1.panel_form_id, 2);
					d2_SetSlotVisibility(d2_Windows[*(int*) ((int) &d2_CurrentWindowId)].id, 0);
				}
				else {
					d2_SetSlotVisibility(d2_Windows[*(int*) ADDR_6ABB00].id, 0);
					d2_SetForm(s1.panel_form_id, 2);
					d2_SetSlotVisibility(d2_Windows[*(int*) ((int) &d2_CurrentWindowId)].id, 1);
				}
				if (s1.v3c != 0 && s1.v38 != 0) {
					d2_CalcTradeCartCost(trade_building, s1.production_bonus, modeFlags);
				}
				else {
					*(int*) ADDR_774698 = 0;
				}
			} while (main_RunFrameLoop((int) d2_RunTradeInventoryPanel, 0x657c7) != 0);
			d2_CloseInventoryPanel();
			ResetDisplayCounters();
			d2_DestroyForm(s1.panel_form_id);
			*(int*) ADDR_774698 = 0;
			if (s3.market_stall_mode != 0) {
				d2_DestroyForm(vA4);
				*(int*) ((int) &sv_SelectedBuilding) = s3.v88;
			}
			d2_DispatchTutorialInput(0x23, (char*) 0, 1, 0);
			return 0;
		}
	}
}
#else
#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/d2_form_window.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
static char str_panel_infopanel_marktstand[] = "panel\\infopanel_marktstand";
static char str_Handel_Handel_Transport[] = "Handel\\Handel_Transport";
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
int d2_LoadForm(int, int, char*);
void d2_DispatchTutorialInput(int, char*, int, int);
int d2_SetForm(int, int);
int d2_CreateButtonRow(int, int, int*, int, ...);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
void d2_DrawPanelFrame(int, int, int);
int io_AppendText(char*, ...);
void d2_ResetBuildingUiSlots(void);
void d2_SetOverlayAnimation(int, int);
int d2_AddElementToWindow(int, int, int, int);
void d2_OpenEntityQuickSlots(int, int, int, short, int);
int gm_HasActiveSpecialObject(char*, int);
int d2_BuildProduktionSlotGrid(int, int);
int d2_LayoutProduktionSlotGrid(int, int, int, int);
int d2_SyncWareProduktionSlotGrid(int, int);
int d2_RefreshWorkshopInventoryGrids(int, int, int, int);
int d2_SyncProduktionSlotGrid(int, int);
int gm_IsWarehouse(int);
int gm_CanTradeWithObject(int, int);
void d2_CloseWindow(int);
int he_StartHandlungSearch(int, int, int, int, int, ...);
int d2_AddWindowValueGauge(int, ...);
int d2_CreateChildWindow(int, int, int, int, int, int);
int d2_SetElementFont(int, int);
int he_fn_Handlung(void);
int gm_NextEntityQueryMatch(void);
void io_FormatTextBuffer(int, int, ...);
int cm_BeginPacketFieldDelta(char*, int);
int cm_AppendCommandSyncField(int, int, int, void*);
void cm_SendSetAttribute(void);
void d2_ShowStatusBanner(int);
int d2_SetControlText(int, int);
int d2_SetFormVisibility(int, int);
void d2_RunTradeRouteEditor(char*);
int d2_GetControlValue(int);
int gm_GetStorageSlotCapacity(int, int);
int d2_AddWindowField(int, int, int, int, int);
int d2_UpdateActiveItemSlots(void);
void d2_AddDisplayCounter(int key, int amt);
int d2_CanCloseWindowDuringTutorial(void);
void d3_EndCameraAndUiMode(void);
float gm_GetSeasonPrice(int, unsigned char);
float gm_RandomFloat01(void);
int ob_TransportFromLager(int, int, int, int, int, float, int, int);
int d2_ShowModalMessageBox(int, int);
int gm_CheckInventoryCapacity(char*, int, int);
int gm_AddTime(int, int, int, int);
int gm_PackGameTime(int, int);
int cm_RequestMoveCredits(int, int, char, int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int cm_RequestChrWalkToDummy(int, int, int, int);
int cm_SendCopyEntityData(int);
float eval_ObjektPreis2Credits(int, int);
int sb_PlayVoice(int, int, int, int, int, int, int);
int gm_CheckEntityStock(int, int, char);
int d2_SellObjectsDialog(int, int);
int cm_DispatchCartTransfer(int, int, int, int);
void cm_CompleteAction0x0f(int);
void d2_CalcTradeCartCost(int, float, int);
int gm_eval_SlotVoll(int, int, int);
int gm_ConvertUnitsToAmount(int, unsigned char);
int cm_RequestClearLagerslot(int, int);
int d2_RunCityScrollMapDialog(int, int, int, int, int);
int gm_CheckEntityType(int);
int d3snd_PlayWorkerOrderVoice(void);
void gm_CalcEntityInventoryStats(int, int*);
int main_RunFrameLoop(int, int);

/* One 0xf0-byte inventory entity slot. Only the eight bytes at +0x0c..+0x18
   and the two three-int arrays at +0xd8 are written by the native body so far;
   everything between them is still an unnamed region. */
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
 * Frame offsets: scalars 0x00..0xb8, repair clock 0xb8, button ids 0xd4,
 * type ids 0xf0, x offsets 0x10c, scroll buttons 0x130, row ids 0x138,
 * entity stats 0x158, dialog workspace 0x210, 16 entity slots of 0xf0 at
 * 0x6d8, two 0x100 text buffers at 0x15d8/0x16d8, int[32] at 0x17d8.
 */
typedef struct TRADE_ENTITY_STATS {
	int slot_count;
	int ware_count;
	int capacity[16];
	unsigned short ware[16];
	int quantity[16];
	int v0A8;
	int v0AC;
	int load_value;
	int storage_kind;
} TRADE_ENTITY_STATS;

/* the repair clock block and the element under the cursor */
typedef struct {
	int repair_time_start;
	int repair_time_hour;
	int repair_time_slice;
	int repair_time_tail;
	int packed_repair_time;
	int max_condition_loss;
	int current_element_id;
} TRADE_PANEL_STATE;

/* control ids filled by d2_CreateButtonRow */
typedef struct {
	int destination_row_id;
	int repair_row_id;
	int new_cart_row_id;
	int sell_row_id;
	int v148;
	int v14C;
	int v150;
	int v154;
} TRADE_PANEL_ROW_IDS;

typedef struct {
	char first_status_buffer[0x100];
	char second_status_buffer[0x100];
	char selected_entity_list[0x80];
} TRADE_PANEL_BUFFERS;

extern char str_empty[];
extern int d2_SelectedEntityUiFlags;
extern unsigned char cm_LastCartEscortCount;
#include "Develop/client_types.h"
extern Slot_778da0 d2_StockUiSlots[16];
extern Slot_778da0 d2_TradeCartUiSlots[8];
extern int d2_InventoryPanelWindowId;
extern D2_FORM_RECORD d2_Forms[];
extern char d2_WareOutputLanes[];
extern Win_1015f40 d2_Windows[0x60];
extern char* d2_InventoryPanelEntity;
static const float flt_0_008 = 0.008f;
extern int d2_PendingTradeCartCostDelta;
extern D2_ITEM_BUTTON d2_InventoryItemButtons[6];
extern int d2_ScrollbarDownButtonId;
extern char* d2_SelectedBuilding;
extern int gm_GameTime;
extern int d2_ViewportWidth;
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x59d110: addresses read from its body (D18) */
#define ADDR_772500 ((int) &d2_FileObjTable)
#define ADDR_779130 ((int) d2_StockUiSlots + 0x390)
#define ADDR_665EE8 ((int) &flt_0_008)
#define ADDR_68AED0 "RollenKurz_s_01"
#define TRADE_ITEM_FORMAT "%s~ %li %s"
#define ADDR_6ABB00 ((int) &d2_InventoryPanelWindowId)
#define TRADE_MARKET_ENTITY ((int) &gm_MarketEntity)
#define ADDR_774698 ((int) &d2_PendingTradeCartCostDelta)
#define ADDR_775318 ((int) &d2_InventoryPanelEntity)
#define ADDR_778DB0 ((int) d2_StockUiSlots + 0x10)
#define ADDR_7796F0 ((int) d2_TradeCartUiSlots + 0x10)
#define ADDR_7798B0 ((int) &d2_TradeCartUiSlots + 0x1d0)
#define ADDR_1015F44 ((int) d2_Windows + 0x4)
#define ADDR_1038148 ((int) d2_Forms + 0x8)
#define TRADE_NEW_CART_TEXT ((int) txt_TextEntries + 0x344)
#define TRADE_REPAIR_TEXT ((int) txt_TextEntries + 0x348)
#define TRADE_DESTINATION_TEXT ((int) txt_TextEntries + 0x34c)
#define TRADE_SELL_TEXT ((int) txt_TextEntries + 0x350)
#define TRADE_STALL_BUTTON_TEXTS ((int) txt_TextEntries + 0x3c8)
#define ADDR_14A5704 ((int) txt_TextEntries + 0x3e4)
#define TRADE_ITEM_NAMES ((int) txt_TextEntries + 0x26a0)
#define TRADE_ITEM_SUFFIX ((int) txt_TextEntries + 0xffa0)
#define TRADE_ROUTE_FLAG_CLEAR_TEXT ((int) txt_TextEntries + 0x10ba8)
#define TRADE_ROUTE_FLAG_SET_TEXT ((int) txt_TextEntries + 0x10bac)
#else
#define ADDR_772500 ((int) &d2_FileObjTable)
#define ADDR_779130 ((int) d2_StockUiSlots + 0x390)
#define ADDR_665EE8 ((int) &flt_0_008)
#define ADDR_68AED0 "RollenKurz_s_01"
#define TRADE_ITEM_FORMAT ((int) "%s~ %li %s")
#define ADDR_6ABB00 ((int) &d2_InventoryPanelWindowId)
#define TRADE_MARKET_ENTITY ((int) &gm_MarketEntity)
#define ADDR_774698 ((int) &d2_PendingTradeCartCostDelta)
#define ADDR_775318 ((int) &d2_InventoryPanelEntity)
#define ADDR_778DB0 ((int) d2_StockUiSlots + 0x10)
#define ADDR_7796F0 ((int) d2_TradeCartUiSlots + 0x10)
#define ADDR_7798B0 ((int) &d2_TradeCartUiSlots + 0x1d0)
#define ADDR_1015F44 ((int) d2_Windows + 0x4)
#define ADDR_1038148 ((int) d2_Forms + 0x8)
#define TRADE_NEW_CART_TEXT ((int) txt_TextEntries + 0x344)
#define TRADE_REPAIR_TEXT ((int) txt_TextEntries + 0x348)
#define TRADE_DESTINATION_TEXT ((int) txt_TextEntries + 0x34c)
#define TRADE_SELL_TEXT ((int) txt_TextEntries + 0x350)
#define TRADE_STALL_BUTTON_TEXTS ((int) txt_TextEntries + 0x3c8)
#define ADDR_14A5704 ((int) txt_TextEntries + 0x3e4)
#define TRADE_ITEM_NAMES ((int) txt_TextEntries + 0x26a0)
#define TRADE_ITEM_SUFFIX ((int) txt_TextEntries + 0xffa0)
#define TRADE_ROUTE_FLAG_CLEAR_TEXT ((int) txt_TextEntries + 0x10ba8)
#define TRADE_ROUTE_FLAG_SET_TEXT ((int) txt_TextEntries + 0x10bac)
#endif
#include "Develop/Units/vfs/txt_text_ids.h"
/* ADDRESS: GOLDTL 0x005ba910 */
/* ADDRESS: GOLDDETL 0x0059d110 */
int d2_RunTradeInventoryPanel(int buildingArg, int modeFlags)
{
	TRADE_PANEL_STATE panel;
	struct {
		int down;
		int up;
	} scroll_ids;
	TRADE_PANEL_ROW_IDS row_ids;
	char dialog_workspace[0x4c8];
	TRADE_INVENTORY_ENTITY_SLOT entity_slots[16];
	TRADE_PANEL_BUFFERS buffers;
	struct {
		int trade_town_index;
		int v38;
		int v3c;
		int v40;
		int item_filter_object;
	} s1;
	struct {
		int has_cart_selection;
		int v4c;
		float production_bonus;
		int repair_button_id;
		int sell_button_id;
	} s2;
	struct {
		int has_active_item_slots;
		float sale_multiplier;
		int is_building_kind_10;
	} s3;
	struct {
		int new_cart_button_id;
		int cart_management_mode;
		int building_prototype;
		int option_control_id;
		int original_building;
		int market_stall_mode;
		float v84;
		int v88;
		float storage_sale_price;
		int previous_option_value;
		int storage_prototype;
		int v98;
		int trade_control_offset;
		int destination_button_id;
	} s4;
	struct {
		int trade_control_id;
		int form_text_control_id;
	} s5;
	char escort_sync_storage;
	int vA4;
	int sold;
	int panel_form_id;
	int v30;

	int trade_building;
	int storage_object;
	int v1c;
	int row_qty;
	int v20;
	int v24;
	int v10;
	int unit_price;
	int row_a;
	int row_b;
	int v28_i;
	float v28_fl;
	int idx;
	int i;
	int j;
	OBJECT_INSTANCE* h;
	int slot_value;
	float repair_price;
	TRADE_INVENTORY_ENTITY_SLOT* e;

	storage_object = 0;
	s1.item_filter_object = 0;
	s4.storage_prototype = 0;
	s4.original_building = buildingArg;
	s4.v88 = 0;
	{
		int item_x_offsets[9] = {0x51, 0, 0, 0x30, 0x71, 0, 0x11, 0x52, 0x93};
		TRADE_ENTITY_STATS stats = {0};
		s1.v38 = 0;
		s3.is_building_kind_10 = 0;
		s1.v40 = 0;
		s1.v3c = 0;
		s2.v4c = 0;
		s3.has_active_item_slots = 0;
		s2.production_bonus = 1.0f;
		s4.previous_option_value = -1;
		{
			int building_button_ids[7] = {-1, -1, -1, -1, -1, -1, -1};
			int building_type_ids[7] = {0x95, 0x92, 0x93, 0x94, 0x97, 0x96, 0x2db};
			vA4 = -1;
			trade_building = buildingArg;
			s4.market_stall_mode = modeFlags & 8;
			if (s4.market_stall_mode != 0) {
				vA4 = d2_LoadForm(*(int*) ((int) &d2_ViewportWidth) + -0x68, 0x106, str_panel_infopanel_marktstand);
				for (i = 0; i < 7; i++) {
					int d;

					d = d2_CreateWindowTextButton(
						0,
						0xc + i * 0x18,
						(int) txt_TextEntries[TXT_ROUTING_CATEGORY_LABELS + i]
					);
					building_button_ids[i] = d;
					if (*(unsigned short*) *(int*) ((int) &sv_SelectedBuilding) == building_type_ids[i]) {
						int k;

						k = d * 0x2f4;
						*(int*) (*(int*) ((int) &d2_Controls) + k + 0x38) = 1;
						*(int*) (*(int*) ((int) &d2_Controls) + k + 0x3c) = 1;
					}
				}
				trade_building = *(int*) TRADE_MARKET_ENTITY;
			}

			*(char*) ((int) &cm_LastCartEscortCount) = 0;
			idx = *(unsigned char*) trade_building;
			s4.building_prototype = *(int*) ((int) &lpGebaeudePROT) + idx + idx * 0x24c;

			if (*(int*) ((int) &sv_SelectedBuilding) != 0) {
				s4.cart_management_mode = modeFlags & 1;
				if (s4.cart_management_mode != 0) {
					/* 0x5bab5a: refresh slot 0xff, then the 0x2a and 0x116 rows */
					s1.item_filter_object =
						(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 2, 0, 0xff, 6);
					storage_object =
						(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 2, 4, 5, 6);
					if (storage_object == 0) {
						storage_object =
							(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 1, 4, 0x11);
						if (storage_object == 0) {
							storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x2a, 6);
							if (storage_object == 0) {
								storage_object =
									(int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x116, 6);
							}
						}
					}
				}
				else if (modeFlags == 2) {
					/* 0x5babe5: the a2 == 2 / a2 == 4 rows, nothing otherwise */
					storage_object = (int)
						gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), modeFlags, 0, 0x1db, 6);
				}
				else if (modeFlags == 4) {
					storage_object =
						(int) gm_QueryEntities(*(int*) (*(int*) ((int) &sv_SelectedBuilding) + 0x14), 2, 0, 0x1dc, 6);
				}
				else {
					goto l_after;
				}
			}
			else {
				s4.cart_management_mode = modeFlags & 1;
				if (s4.cart_management_mode != 0) {
					/* 0x5bac1b: entity slot rows without an open container */
					storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x2a, 6);
					if (storage_object == 0) {
						storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x116, 6);
					}
				}
				else if (modeFlags == 2) {
					storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), modeFlags, 0, 0x1db, 6);
				}
				else if (modeFlags == 4) {
					storage_object = (int) gm_QueryEntities(*(int*) (trade_building + 0x5d), 2, 0, 0x1dc, 6);
				}
				else {
					goto l_after;
				}
			}
			if (storage_object == 0) {
				goto l_after;
			}

			/* 0x5bac7d: the packet header word indexes the 0x41-byte record table */
			{
				int pk;

				pk = *(unsigned short*) (char*) storage_object;
				s4.storage_prototype = pk + (*(int*) ((int) &lpObjektePROT) + (pk << 6));
			}

		l_after:
			/* 0x5bac98: clear the 16 entity slots */
			for (i = 0; i < 16; i++) {
				entity_slots[i].entity_control_id = -1;
				entity_slots[i].child_window_id = -1;
				entity_slots[i].entity_gauge_id = -1;
				entity_slots[i].entity_icon_id = -1;
				entity_slots[i].entity_ptr = 0;
				entity_slots[i].action_ptr = 0;
				entity_slots[i].is_selected = 0;
				for (j = 0; j < 3; j++) {
					entity_slots[i].item_control_ids[j] = -1;
					entity_slots[i].item_capacity_gauge_ids[j] = -1;
				}
			}

			/* 0x5bacd6: open the panel window and select its fourth page */
			d2_DispatchTutorialInput(0x23, (char*) buildingArg, 0, 0);
			panel_form_id = d2_LoadForm(0, 0, str_Handel_Handel_Transport);
			d2_CenterDialogWindows(panel_form_id);
			d2_SetForm(panel_form_id, 4);

			if (s4.cart_management_mode != 0) {
				/* 0x5bad0e: four row ids through the shared layout helper */
				d2_CreateButtonRow(
					*(int*) ((int) &d2_CurrentWindowId),
					0,
					&row_ids.destination_row_id,
					4,
					*(int*) TRADE_DESTINATION_TEXT,
					*(int*) TRADE_REPAIR_TEXT,
					*(int*) TRADE_NEW_CART_TEXT,
					*(int*) TRADE_SELL_TEXT
				);
				s4.destination_button_id = row_ids.destination_row_id;
				s4.new_cart_button_id = row_ids.new_cart_row_id;
				s2.sell_button_id = row_ids.sell_row_id;
				s1.trade_town_index = *(unsigned char*) &gm_ActiveTownIndex;
				s2.repair_button_id = row_ids.repair_row_id;
			}
			else {
				/* 0x5bad6d: one row id, then the entity's own selection field */
				d2_CreateButtonRow(
					*(int*) ((int) &d2_CurrentWindowId),
					0,
					&row_ids.destination_row_id,
					1,
					*(int*) TRADE_DESTINATION_TEXT
				);
				s4.destination_button_id = row_ids.destination_row_id;
				s2.repair_button_id = -1;
				s4.new_cart_button_id = -1;
				s2.sell_button_id = -1;
				s1.trade_town_index = *(int*) (trade_building + 0x65);
			}

			/* 0x5bada3: page zero, then the transport-entity branch */
			d2_SetForm(panel_form_id, 0);

			if (modeFlags == 2) {
				s1.v40 = 1;
				s2.production_bonus = gm_CalcLevelProductionBonus(*(unsigned short*) ((int) &gm_LocalPlayerSlot));
			}
			else if (modeFlags == 4) {
				s1.v3c = 1;
				s2.production_bonus = gm_CalcLevelProductionBonus(*(unsigned short*) ((int) &gm_LocalPlayerSlot));
			}
			else if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
				if (*(char*) s4.building_prototype == 0xa) {
					s3.is_building_kind_10 = 1;
					/* 0x5bae4e: the owner lookup now goes through the building the search returns */
					s4.original_building = (int) gm_StartFilteredEntitySearch(1, 0, 0x44);
					s1.v40 = 1;
					s2.production_bonus = gm_CalcLevelProductionBonus(*(unsigned short*) ((int) &gm_LocalPlayerSlot));
				}
				s1.v3c = 1;
				if (s2.repair_button_id != -1) {
					d2_SetSlotVisibility(s2.repair_button_id, 0);
				}
				if (s4.new_cart_button_id != -1) {
					d2_SetSlotVisibility(s4.new_cart_button_id, 0);
				}
				if (s2.sell_button_id != -1) {
					d2_SetSlotVisibility(s2.sell_button_id, 0);
				}
			}
			else {
				s2.v4c = 1;
			}

			d2_SetForm(panel_form_id, 0);

			/* 0x5baec2: status-line message id for the current container state */
			if (*(int*) ((int) &d2_VisitedBuilding) == 0 && *(int*) ((int) &d2_InteriorBuilding) == 0) {
				d2_DrawPanelFrame(*(int*) ((int) &d2_CurrentWindowId), 0x70b, 0x73f);
			}
			else {
				int msg;
				unsigned char kind;

				kind = *(unsigned char*) s4.building_prototype;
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
				if (s1.v3c == 0) {
					d2_DrawPanelFrame(*(int*) ((int) &d2_CurrentWindowId), msg, 0x741);
				}
				else {
					d2_DrawPanelFrame(*(int*) ((int) &d2_CurrentWindowId), msg, 0x73f);
				}
			}

			D2_WINDOW_SCROLLBAR(
				0x270,
				0x15c,
				*(int*) ((int) &d2_CurrentWindowId),
				D2_GET_FORM_WINDOW(panel_form_id, 2),
				0x5e2,
				&scroll_ids.down,
				&scroll_ids.up,
				&s5.form_text_control_id
			);
			*(int*) (*(int*) ((int) &d2_Controls) + s5.form_text_control_id * 0x2f4 + 0x84) = 0x54;
			d2_SetForm(panel_form_id, 3);

			if (modeFlags == 2) {
				io_AppendText((char*) (0xd0), (char*) (((int) gm_TownTable) + *(int*) (trade_building + 0x65) * 0x2f4));
			}
			else if (modeFlags == 4) {
				io_AppendText((char*) (0xcf), (char*) (((int) gm_TownTable) + *(int*) (trade_building + 0x65) * 0x2f4));
			}
			else if (
				*(int*) ((int) &sv_SelectedBuilding) != 0 && *(int*) ((int) &d2_VisitedBuilding) == 0 &&
				*(int*) ((int) &d2_InteriorBuilding) == 0
			) {
				io_AppendText((char*) (0x9a8 + *(unsigned short*) (*(int*) ((int) &sv_SelectedBuilding)) * 2));
			}
			else {
				if (s1.v3c == 0) {
					io_AppendText((char*) (0xcc));
				}
				else {
					io_AppendText((char*) (0xcd));
				}
			}

			d2_SetForm(panel_form_id, 2);
			d2_ResetBuildingUiSlots();
			d2_SetOverlayAnimation(0, 0);
			d2_SetForm(panel_form_id, 0);

			d2_OpenEntityQuickSlots(
				*(int*) ((int) &d2_CurrentWindowId),
				0x172,
				0x64,
				*(unsigned short*) ((int) &gm_LocalPlayerSlot),
				0x1f3c
			);
			d2_SetForm(panel_form_id, 0);
			s4.option_control_id = d2_AddElementToWindow(0x261, 0xd2, 0x528, *(int*) ((int) &d2_CurrentWindowId));
			{
				int k;
				k = s4.option_control_id * 0x2f4;
				*(int*) (*(int*) ((int) &d2_Controls) + k + 0x1d0) = 3;
				*(int*) (*(int*) ((int) &d2_Controls) + k + 0x58) = 1;
			}
			s5.trade_control_id = d2_AddElementToWindow(0x261, 0x104, 0x527, *(int*) ((int) &d2_CurrentWindowId));
			s4.trade_control_offset = s5.trade_control_id * 0x2f4;
			*(int*) (*(int*) ((int) &d2_Controls) + s4.trade_control_offset + 0x1d0) = 3;
			d2_ResetUiInputAndBounds();

			do {
				/* 0x5bb193: entity gate, then the trade-row lookup for the status code */
				if ((*(int*) ((int) &d2_SelectedEntityUiFlags) & 0x200) == 0 &&
					gm_IsGebaeudeOpen((unsigned char*) trade_building, 0, 0) == 0) {
					if (*(short*) ((int) &gm_LocalPlayerSlot) != *(short*) (trade_building + 0x27)) {
						s1.v40 = 0;
						s1.v3c = 0;
						s2.v4c = 0;
					}
					else {
						s2.v4c = 1;
					}
				}
				else if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
					if (*(char*) s4.building_prototype == 0xa) {
						s3.is_building_kind_10 = 1;
						s1.v40 = 1;
					}
					s1.v3c = 1;
				}
				else {
					s2.v4c = 1;
				}
				if (gm_HasActiveSpecialObject(
						(char*) (((int) gm_EntitySlotTable) +
								 (int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot)) * 0x21c),
						0x299
					) != 0) {
					s1.v3c = 1;
				}
				/* 0x5bb232: push the matching selection row into slot s4.v88 */
				if (s4.market_stall_mode != 0 && *(int*) ((int) &d2_DialogButtonAction) != -1) {
					for (i = 0; i < 7; i++) {
						if (*(int*) ((int) &d2_CurrentElementId) == building_button_ids[i]) {
							s4.v88 = (int) gm_QueryEntities(0, 2, 7, 0, building_type_ids[i]);
							*(int*) ((int) &d2_DialogCloseRequested) = 1;
						}
					}
				}

				/* 0x5bb287: hand the selected packet to the matching dialog module */
				if (*(char*) s4.building_prototype == 0xa) {
					if (storage_object != 0) {
						s1.v38 = d2_BuildProduktionSlotGrid(storage_object, s1.item_filter_object);
						d2_LayoutProduktionSlotGrid(panel_form_id, 1, 1, trade_building);
					}
				}
				else {
					if (storage_object != 0) {
						if (*(char*) s4.storage_prototype == 5) {
							s1.v38 = d2_SyncWareProduktionSlotGrid(trade_building, storage_object);
							d2_RefreshWorkshopInventoryGrids(panel_form_id, 1, 1, trade_building);
						}
						else if (*(char*) s4.storage_prototype == 0x11) {
							s1.v38 = d2_SyncProduktionSlotGrid(trade_building, storage_object);
							d2_DrawProduktionSlotGrid(panel_form_id, 1, 1, trade_building, (short*) storage_object);
						}
					}
				}

				/* 0x5bb30b: release every entity slot and the handles it owns */
				for (i = 0; i < 16; i++) {
					if (entity_slots[i].entity_ptr == 0) {
						continue;
					}
					{
						if (gm_QueryEntities(
								*(int*) (s4.original_building + 0x5d),
								2,
								1,
								*(int*) (entity_slots[i].entity_ptr + 2),
								3,
								(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot))
							) == 0 ||
							entity_slots[i].action_ptr != 0 ||
							(gm_IsWarehouse(buildingArg) != 0 &&
							 gm_CanTradeWithObject(buildingArg, entity_slots[i].entity_ptr) == 0)) {
							if (entity_slots[i].entity_control_id != -1) {
								entity_slots[i].entity_ptr = 0;
								d2_DestroyElement(entity_slots[i].entity_control_id);
								entity_slots[i].entity_control_id = -1;
								entity_slots[i].action_ptr = 0;
							}
							for (j = 0; j < 3; j++) {
								if (entity_slots[i].item_control_ids[j] != -1) {
									d2_DestroyElement(entity_slots[i].item_control_ids[j]);
									d2_RemoveElement(entity_slots[i].item_capacity_gauge_ids[j]);
									entity_slots[i].item_control_ids[j] = -1;
									entity_slots[i].item_capacity_gauge_ids[j] = -1;
								}
							}
							d2_RemoveElement(entity_slots[i].entity_gauge_id);
							entity_slots[i].entity_gauge_id = -1;
							d2_DestroyElement(entity_slots[i].entity_icon_id);
							entity_slots[i].entity_icon_id = -1;
							d2_DestroyElement(entity_slots[i].trade_route_control_id);
							entity_slots[i].trade_route_control_id = -1;
							if (entity_slots[i].child_window_id != -1) {
								d2_CloseWindow(entity_slots[i].child_window_id);
								entity_slots[i].child_window_id = -1;
							}
						}
					}
				}

				/* 0x5bb419: fill the visible slot table from the trade container */
				v20 = (int) gm_QueryEntities(
					*(int*) (s4.original_building + 0x5d),
					2,
					4,
					0x1d,
					3,
					(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot))
				);
				for (v30 = 0; v30 < 0x10; v20 = gm_NextEntityQueryMatch(), v30++) {
					if (v20 == 0) {
						break;
					}
					d2_SetForm(panel_form_id, 2);
					if (gm_IsWarehouse(buildingArg) != 0) {
						if (gm_CanTradeWithObject(buildingArg, v20) == 0) {
							continue;
						}
					}
					/* an entity that already owns a slot is left where it is */
					for (i = 0; i < 16; i++) {
						if (entity_slots[i].entity_ptr != 0 &&
							*(int*) (entity_slots[i].entity_ptr + 2) == *(int*) (v20 + 2)) {
							break;
						}
					}
					if (i < 16) {
						continue;
					}
					for (i = 0; 16 > i; i++) {
						if (entity_slots[i].entity_ptr == 0) {
							break;
						}
					}
					j = he_StartHandlungSearch(
						3,
						0,
						0xf,
						2,
						(*(unsigned short*) ((int) &gm_LocalPlayerSlot)),
						3,
						*(int*) (v20 + 2)
					);
					if (i >= 16) {
						continue;
					}
					if (j != 0) {
						continue;
					}
					{
						int ctrl_id;
						int icon_id;
						int route_id;
						int child_win;
						int k;

						entity_slots[i].entity_ptr = v20;
						j = i * ((int) (*(short*) (*(int*) ADDR_772500 + 0x1ee7a)) + 0x16);
						ctrl_id = d2_AddElementToWindow(
							0x10,
							j + 0x16,
							0x4ae + (int) (*(unsigned short*) v20),
							*(int*) ((int) &d2_CurrentWindowId)
						);
						entity_slots[i].entity_control_id = ctrl_id;
						v1c = j + 0x54;
						icon_id = d2_AddElementToWindow(0x18, v1c, 0x5e8, *(int*) ((int) &d2_CurrentWindowId));
						entity_slots[i].entity_icon_id = icon_id;
						route_id = d2_AddElementToWindow(0xac, v1c, 0x5eb, *(int*) ((int) &d2_CurrentWindowId));
						entity_slots[i].trade_route_control_id = route_id;
						v1c = ctrl_id;
						k = icon_id * 0x2f4;
						*(int*) (*(int*) ((int) &d2_Controls) + k + 0x5c) = 1;
						*(int*) (*(int*) ((int) &d2_Controls) + k + 0x1d0) = 0x43;
						*(char*) (*(int*) ((int) &d2_Controls) + k + 0xcc) = *(char*) ((int) str_empty);
						k = route_id * 0x2f4;
						*(int*) (*(int*) ((int) &d2_Controls) + k + 0x5c) = 1;
						*(int*) (*(int*) ((int) &d2_Controls) + k + 0x1d0) = 0x43;
						strcpy(
							(char*) (*(int*) ((int) &d2_Controls) + k + 0xcc),
							txt_TextEntries[TXT_TRADE_ROUTE_DEFAULT_NAME]
						);
						d2_SetElementFont(route_id, 0x54);
						entity_slots[i].entity_gauge_id = d2_AddWindowValueGauge(
							0x4b,
							j + 0x59,
							0x50,
							0,
							0x64,
							0x65,
							0x2a,
							*(int*) ((int) &d2_CurrentWindowId)
						);
						j += 0x26;
						child_win =
							d2_CreateChildWindow(0x10, j, 0xc8, 0x40, 0x10, *(int*) ((int) &d2_CurrentWindowId));
						entity_slots[i].child_window_id = child_win;
						d2_SetElementFont(*(int*) (((int) d2_WindowElementIdView) + child_win * 0x3cc), 0x53);
						*(int*) (*(int*) ((int) &d2_Controls) + v1c * 0x2f4 + 0x5c) = 1;
					}
					i = he_StartHandlungSearch(2, 3, *(int*) (v20 + 2), 0, 0x11);
					while (i != 0) {
						memcpy((char*) (i + 0x52), &gm_GameTime, 14);
						*(int*) (i + 0x70) = -1;
						i = he_fn_Handlung();
					}
				}

				/* 0x5bb720: rebind each slot to the row the container returned for it */
				idx = (int) &entity_slots[0].action_ptr;
				for (i = 0x10; i != 0; i--) {
					*(int*) idx = 0;
					idx += 0xf0;
				}
				i = he_StartHandlungSearch(2, 0, 0xf, 2, (*(unsigned short*) ((int) &gm_LocalPlayerSlot)));
				if (i != 0) {
					do {
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0 &&
								*(int*) (i + 0xac) == *(int*) (entity_slots[j].entity_ptr + 2)) {
								entity_slots[j].action_ptr = i;
							}
						}
						i = he_fn_Handlung();
					} while (i != 0);
				}
				s2.has_cart_selection = 0;
				for (v30 = 0; v30 < 16; v30++) {
					/* 0x5bb798: per-slot panel refresh */
					if (entity_slots[v30].child_window_id != -1) {
						*(int*) ((int) &d2_CurrentWindowId) = entity_slots[v30].child_window_id;
						io_AppendText(str_dollar_C);
					}
					idx = entity_slots[v30].entity_ptr;
					if (idx != 0) {
						gm_CalcEntityInventoryStats(idx, (int*) &stats);
						for (j = 0; j < stats.slot_count; j++) {
							int elem = entity_slots[v30].item_control_ids[j];
							if (elem != -1) {
								int k = elem * 0xbd;
								if (s1.v38 != 0) {
									((int*) (*(int*) ((int) &d2_Controls) + 0x4c))[k] = 1;
								}
								else {
									((int*) (*(int*) ((int) &d2_Controls) + 0x4c))[k] = 0;
								}
							}
						}
						if ((*(char*) (idx + 0x13) & 0x20) != 0) {
							io_AppendText("$Z%s", 0xde);
						}
						if (entity_slots[v30].entity_gauge_id != -1) {
							d2_SetElementValue(
								entity_slots[v30].entity_gauge_id,
								0,
								0x64,
								(int) (*(unsigned char*) (idx + 0x12))
							);
						}
						if (entity_slots[v30].entity_icon_id != -1) {
							{
								int icon_id = entity_slots[v30].entity_icon_id;
								int icon_off;

								i = (int) (*(signed char*) (idx + 0x28)) + 0x5e8;
								icon_off = icon_id * 0x2f4;
								if (*(int*) (*(int*) ((int) &d2_Controls) + icon_off + 8) != i) {
									d2_SetElementImage(icon_id, i);
								}
								j = gm_CalcEscortCost(stats.load_value, (*(signed char*) (idx + 0x28)));
								io_FormatTextBuffer(
									*(int*) ((int) &d2_Controls) + icon_off + 0xcc,
									(int) (*(signed char*) (idx + 0x28)) + 0xe4,
									j
								);
								if (*(int*) ((int) &d2_DialogButtonAction) != -1 &&
									*(int*) ((int) &d2_CurrentElementId) == icon_id) {
									if ((*(char*) (idx + 0x20) & 1) == 0) {
										*(signed char*) (idx + 0x28) = (((int) (*(signed char*) (idx + 0x28)) + 1) % 3);
										escort_sync_storage = *(signed char*) (idx + 0x28);
										cm_BeginPacketFieldDelta((char*) idx, *(int*) (idx + 2));
										cm_AppendCommandSyncField(1, 1, 0x28, &escort_sync_storage);
										cm_SendSetAttribute();
									}
									else {
										d2_ShowStatusBanner((int) txt_TextEntries[TXT_TRADE_INVENTORY_BANNER]);
									}
								}
							}
						}
						/* 0x5bb937: item handle, selection frame and the list of owned rows */
						{
							int route_id = entity_slots[v30].trade_route_control_id;
							if (route_id != -1) {
								if (*(char*) (idx + 0x33) != 0) {
									d2_SetControlText(route_id, *(int*) TRADE_ROUTE_FLAG_SET_TEXT);
								}
								else {
									d2_SetControlText(route_id, *(int*) TRADE_ROUTE_FLAG_CLEAR_TEXT);
								}
							}
							if (*(int*) ((int) &d2_DialogButtonAction) != -1 &&
								*(int*) ((int) &d2_CurrentElementId) == route_id && (*(char*) (idx + 0x20) & 1) == 0) {
								d2_SetFormVisibility(panel_form_id, 0);
								d2_RunTradeRouteEditor((char*) idx);
								d2_SetFormVisibility(panel_form_id, 1);
							}
						}
						{
							int ctrl_off;
							if ((*(char*) (idx + 0x13) & 0x20) != 0 || (*(char*) (idx + 0x20) & 1) != 0) {
								entity_slots[v30].is_selected = 0;
								ctrl_off = entity_slots[v30].entity_control_id * 0x2f4;
								*(int*) (*(int*) ((int) &d2_Controls) + ctrl_off + 0x60) = 1;
							}
							else {
								ctrl_off = entity_slots[v30].entity_control_id * 0x2f4;
								*(int*) (*(int*) ((int) &d2_Controls) + ctrl_off + 0x60) = 0;
							}
							if (entity_slots[v30].is_selected != 0) {
								*(int*) (*(int*) ((int) &d2_Controls) + ctrl_off + 0x3c) = 1;
							}
							else {
								*(int*) (*(int*) ((int) &d2_Controls) + ctrl_off + 0x3c) = 0;
							}
						}
						gm_CalcEntityInventoryStats(idx, (int*) &stats);
						d2_SetForm(panel_form_id, 2);
						{
							for (v28_i = 0; v28_i < stats.slot_count; v28_i++) {
								j = -1;
								for (i = 0; i < stats.ware_count; i++) {
									if (entity_slots[v30].item_control_ids[v28_i] != -1 && stats.ware[i] != 0 &&
										(int) stats.ware[i] + 0xdf ==
											*(int*) (*(int*) ((int) &d2_Controls) +
													 entity_slots[v30].item_control_ids[v28_i] * 0x2f4 + 8)) {
										j = i;
										break;
									}
								}
								if (j == -1) {
									if (entity_slots[v30].item_control_ids[v28_i] != -1) {
										d2_DestroyElement(entity_slots[v30].item_control_ids[v28_i]);
										if (entity_slots[v30].item_capacity_gauge_ids[v28_i] != -1) {
											d2_RemoveElement(entity_slots[v30].item_capacity_gauge_ids[v28_i]);
										}
										entity_slots[v30].item_control_ids[v28_i] = -1;
										entity_slots[v30].item_capacity_gauge_ids[v28_i] = -1;
									}
								}
							}
						}
						/* 0x5bbaed: draw the row list of this slot */
						for (v24 = 0; v24 < stats.ware_count; v24++) {
							if (stats.ware[v24] == 0) {
								continue;
							}
							for (v20 = 0; v20 < stats.slot_count; v20++) {
								if (entity_slots[v30].item_control_ids[v20] != -1 &&
									*(int*) (*(int*) ((int) &d2_Controls) +
											 entity_slots[v30].item_control_ids[v20] * 0x2f4 + 8) ==
										(int) stats.ware[v24] + 0xdf) {
									int* qty_ptr;

									i = entity_slots[v30].item_control_ids[v20];
									j = d2_GetControlValue(i);
									if (j > 0) {
										s2.has_cart_selection = 1;
									}
									qty_ptr = &stats.quantity[v24];
									row_qty = stats.capacity[v24];
									d2_SetElementValue(i, 0, *qty_ptr, j);
									j = *qty_ptr - j;
									d2_SetElementValue(entity_slots[v30].item_capacity_gauge_ids[v20], 0, row_qty, j);
									{
										int k;
										k = i * 0x2f4;
										*(int*) (*(int*) ((int) &d2_Controls) + k + 0x1d0) = 0x22;
										*(int*) (*(int*) ((int) &d2_Controls) + k + 0x1dc) = -1;
										*(int*) (*(int*) ((int) &d2_Controls) + k + 0x1e0) = 0;
										*(int*) (*(int*) ((int) &d2_Controls) + k + 0x6c) = 1;
									}
									sprintf(
										(char*) (*(int*) ((int) &d2_Controls) + i * 0x2f4 + 0xcc),
										(const char*) TRADE_ITEM_FORMAT,
										*(int*) (TRADE_ITEM_NAMES + (int) stats.ware[v24] * 8),
										j,
										*(int*) TRADE_ITEM_SUFFIX
									);
									break;
								}
							}
							if (v20 < stats.slot_count) {
								continue;
							}
							for (i = 0; i < stats.slot_count; i++) {
								if (entity_slots[v30].item_control_ids[i] == -1) {
									int cap;
									int y;

									cap = gm_GetStorageSlotCapacity(stats.storage_kind, stats.ware[v24]);
									j = (&item_x_offsets[0])
										[3 * ((int) (*(unsigned short*) entity_slots[v30].entity_ptr) - 0x134) + i];
									j -= *(int*) (ADDR_1015F44 + *(int*) ((int) &d2_CurrentWindowId) * 0x3cc);
									j += *(int*) (*(int*) ((int) &d2_Controls) +
												  entity_slots[v30].entity_control_id * 0x2f4 + 0x10);
									y = ((int) (*(short*) (*(int*) ADDR_772500 + 0x1ee7a)) + 0x16) * v30 + 0x1e;
									entity_slots[v30].item_capacity_gauge_ids[i] = d2_AddWindowValueGauge(
										j - 8,
										y - 5,
										0x2f,
										0,
										cap,
										0x6a,
										0x2d,
										*(int*) ((int) &d2_CurrentWindowId)
									);
									{
										int d;
										d = d2_AddWindowField(
											j,
											y,
											(int) stats.ware[v24] + 0xdf,
											0x8a,
											*(int*) ((int) &d2_CurrentWindowId)
										);
										entity_slots[v30].item_control_ids[i] = d;
										d2_SetElementFont(d, 0x54);
									}
									break;
								}
							}
						}
					}
				}

				/* 0x5bbdd5: keep the row selection cursor in sync with the open container */
				if (*(int*) ADDR_6ABB00 != -1) {
					if (s1.v38 == 0) {
						s3.has_active_item_slots = d2_UpdateActiveItemSlots();
						i = d2_GetControlValue(s4.option_control_id);
						if (s4.previous_option_value != i) {
							if (i != 0) {
								d2_SetSlotVisibility(
									*(int*) (((int) d2_WindowElementIdView) + *(int*) ADDR_6ABB00 * 0x3cc),
									1
								);
								d2_SetForm(panel_form_id, 2);
								d2_SetSlotVisibility(
									*(int*) (((int) d2_WindowElementIdView) +
											 *(int*) ((int) &d2_CurrentWindowId) * 0x3cc),
									0
								);
							}
							else {
								d2_SetSlotVisibility(
									*(int*) (((int) d2_WindowElementIdView) + *(int*) ADDR_6ABB00 * 0x3cc),
									0
								);
								d2_SetForm(panel_form_id, 2);
								d2_SetSlotVisibility(
									*(int*) (((int) d2_WindowElementIdView) +
											 *(int*) ((int) &d2_CurrentWindowId) * 0x3cc),
									1
								);
							}
						}
						s4.previous_option_value = i;
					}
					else {
						d2_UpdateActiveItemSlots();
					}
				}
				/* 0x5bbeb7: mark the open container row in the item table */
				j = 0;
				i = 0;
				for (idx = 0; idx < 16; idx++) {
					if (entity_slots[idx].entity_ptr == 0 || entity_slots[idx].is_selected == 0) {
						continue;
					}
					if (*(unsigned char*) (entity_slots[idx].entity_ptr + 0x12) < 0x64) {
						j = 1;
					}
					i++;
				}
				if (i != 0) {
					{
						int k;
						k = s4.destination_button_id * 0x2f4;
						*(int*) (*(int*) ((int) &d2_Controls) + k + 0x4c) = 0;
						*(int*) (*(int*) ((int) &d2_Controls) + k + 0x60) = 0;
					}
					if (s2.sell_button_id != -1) {
						{
							int k;
							k = s2.sell_button_id * 0x2f4;
							*(int*) (*(int*) ((int) &d2_Controls) + k + 0x4c) = 0;
							*(int*) (*(int*) ((int) &d2_Controls) + k + 0x60) = 0;
						}
					}
					if (s4.cart_management_mode != 0) {
						/* the native body also stores through a -1 row here */
						if (j == 0 || s2.repair_button_id == -1) {
							int k = s2.repair_button_id * 0x2f4;
							*(int*) (*(int*) ((int) &d2_Controls) + k + 0x4c) = 1;
							*(int*) (*(int*) ((int) &d2_Controls) + k + 0x60) = 1;
						}
						else {
							int k = s2.repair_button_id * 0x2f4;
							*(int*) (*(int*) ((int) &d2_Controls) + k + 0x4c) = 0;
							*(int*) (*(int*) ((int) &d2_Controls) + k + 0x60) = 0;
						}
					}
				}
				else {
					{
						int k;
						k = s4.destination_button_id * 0x2f4;
						*(int*) (*(int*) ((int) &d2_Controls) + k + 0x4c) = 1;
						*(int*) (*(int*) ((int) &d2_Controls) + k + 0x60) = 1;
					}
					if (s4.cart_management_mode != 0) {
						if (s2.sell_button_id != -1) {
							{
								int k;
								k = s2.sell_button_id * 0x2f4;
								*(int*) (*(int*) ((int) &d2_Controls) + k + 0x4c) = 1;
								*(int*) (*(int*) ((int) &d2_Controls) + k + 0x60) = 1;
							}
						}
						if (s2.repair_button_id != -1) {
							{
								int k;
								k = s2.repair_button_id * 0x2f4;
								*(int*) (*(int*) ((int) &d2_Controls) + k + 0x4c) = 1;
								*(int*) (*(int*) ((int) &d2_Controls) + k + 0x60) = 1;
							}
						}
					}
				}
				if (s1.v38 == 0 && s3.has_active_item_slots == 0) {
					ResetDisplayCounters();
				}
				if (s2.has_cart_selection != 0) {
					/* 0x5bbff0: refresh the three owned-row handles of every filled slot */
					for (v10 = 0; v10 < 16; v10++) {
						if (entity_slots[v10].entity_ptr != 0) {
							for (j = 0; j < 3; j++) {
								if (entity_slots[v10].item_capacity_gauge_ids[j] != -1) {
									i = entity_slots[v10].item_control_ids[j];
									((int (*)(int, int)) d2_AddDisplayCounter)(
										*(int*) (*(int*) ((int) &d2_Controls) + i * 0x2f4 + 8),
										d2_GetControlValue(i)
									);
								}
							}
						}
					}
				}

				/* 0x5bc052: tear the display counters down before the panel reloads */
				if (*(int*) ((int) &io_RightButtonReleased) != 0) {
					if (CountDisplayCounters() != 0) {
						d2_ClearSelectedControl();
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0) {
								for (i = 0; i < 3; i++) {
									if (entity_slots[j].item_control_ids[i] != -1) {
										d2_SetElementValue(entity_slots[j].item_control_ids[i], 0, 0, 0);
									}
								}
							}
						}
						for (idx = ADDR_7796F0; idx < ADDR_7798B0; idx += 0x38) {
							if (*(int*) idx != -1) {
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
						}
						for (idx = ADDR_778DB0; idx < ADDR_779130; idx += 0x38) {
							if (*(int*) idx != -1) {
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
						}
						for (idx = ((int) d2_InventoryItemButtons); idx < ((int) &d2_ScrollbarDownButtonId); idx += 8) {
							if (*(int*) (idx + 4) != 0) {
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
						}
						s2.has_cart_selection = 0;
						s1.v38 = 0;
						s3.has_active_item_slots = 0;
						ResetDisplayCounters();
					}
					else {
						/* 0x5bc131: the panel's own row, or the pending dialog refresh */
						i = s4.option_control_id;
						if (d2_GetControlValue(i) != 0) {
							d2_SetElementValue(i, 0);
							s4.previous_option_value = 0;
						}
						else if (d2_CanCloseWindowDuringTutorial() == 1) {
							*(int*) ((int) &d2_DialogCloseRequested) = 1;
							if (s4.v88 == 0 && *(int*) ((int) &d2_SelectedBuilding) == 0) {
								d3_EndCameraAndUiMode();
							}
						}
					}
				}

				if (*(int*) ((int) &d2_DialogButtonAction) != -1 && s2.has_cart_selection == 0) {
					if (s1.v38 != 0) {
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0 &&
								entity_slots[j].entity_control_id == *(int*) ((int) &d2_CurrentElementId)) {
								if ((*(char*) (entity_slots[j].entity_ptr + 0x20) & 1) != 0) {
									d2_ShowStatusBanner((int) txt_TextEntries[TXT_TRADE_INVENTORY_BANNER]);
								}
								else {
									entity_slots[j].is_selected = 1;
									idx = entity_slots[j].entity_ptr;
									if (idx != 0) {
										if (s1.v3c == 0 && s2.v4c == 0) {
											io_FormatTextBuffer(
												(int) buffers.first_status_buffer,
												0xee,
												trade_building
											);
											d2_ShowStatusBanner((int) buffers.first_status_buffer);
										}
										else {
											idx = (int) gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
											d2_ClearSelectedControl();
											if (gm_RandomFloat01() < 0.25f) {
												ob_TransportFromLager(
													*(int*) (idx + 2),
													storage_object,
													trade_building,
													s1.v3c,
													0,
													s2.production_bonus,
													s1.trade_town_index,
													modeFlags
												);
											}
											else {
												ob_TransportFromLager(
													*(int*) (idx + 2),
													storage_object,
													trade_building,
													s1.v3c,
													0,
													1.0f,
													s1.trade_town_index,
													modeFlags
												);
											}
										}
									}
								}
								break;
							}
						}
					}
					else {
						/* 0x5bc3fa: without a container the slot flags are only toggled */
						if (s3.has_active_item_slots != 0) {
							goto l_5bc453;
						}
						for (j = 0; j < 16; j++) {
							if (entity_slots[j].entity_ptr != 0 &&
								*(int*) ((int) &d2_CurrentElementId) == entity_slots[j].entity_control_id) {
								if ((*(char*) (entity_slots[j].entity_ptr + 0x20) & 1) != 0) {
									d2_ShowStatusBanner((int) txt_TextEntries[TXT_TRADE_INVENTORY_BANNER]);
								}
								else {
									entity_slots[j].is_selected = entity_slots[j].is_selected == 0;
								}
							}
						}
					}
				}
				else {
				l_5bc453:
					/* 0x5bc453: the row id of the selection against the shared row tables */
					j = s3.has_active_item_slots;
					idx = ((int*) ADDR_1038148)[panel_form_id * 0xaf];
					if (*(int*) ((int) &d2_HoveredWindow) == idx && j != 0 &&
						*(int*) ((int) &io_LeftButtonClicked) != 0) {
						if (s2.v4c != 0) {
							/* 0x5bc494: every trade entry of the current row */
							for (i = ((int) d2_InventoryItemButtons); i < ((int) &d2_ScrollbarDownButtonId); i += 8) {
								int slot;

								if (*(int*) (i + 4) == 0) {
									continue;
								}
								slot = (*(unsigned short*) *(int*) (i + 4));
								idx = 1;
								j = d2_GetControlValue(*(int*) i);
								if (j == 0) {
									continue;
								}
								if (s1.v40 != 0) {
									if (s3.is_building_kind_10 != 0) {
										s4.storage_sale_price = gm_GetSeasonPrice(slot, s1.trade_town_index) * 0.9;
									}
									else {
										s4.storage_sale_price = gm_GetSeasonPrice(slot, s1.trade_town_index) *
																*(float*) (trade_building + 0x49);
									}
								}
								else {
									s4.storage_sale_price = 0.0f;
								}
								if (s1.item_filter_object != 0 &&
									gm_QueryEntities(*(int*) (s1.item_filter_object + 0x14), 1, 0, slot) == 0) {
									idx = 0;
								}
								j = gm_eval_SlotVoll(storage_object, slot, j);
								if (idx == 0 || j == 0) {
									continue;
								}
								cm_SendSellObjekt(
									*(int*) (storage_object + 2),
									*(int*) (*(int*) ADDR_775318 + 4),
									slot,
									j,
									s1.trade_town_index,
									(s4.storage_sale_price)
								);
								d2_SetElementValue(*(int*) i, 0, 0x64, 0);
							}
						}
						else {
							/* 0x5bc5a2: no trade entry, refresh the pick slot text */
							io_FormatTextBuffer((int) (dialog_workspace + 0x348), 0xef);
							d2_ShowModalMessageBox((int) (dialog_workspace + 0x348), 0x100);
						}
					}
					else if (
						*(int*) ((int) &d2_HoveredWindow) == *(int*) ADDR_6ABB00 &&
						*(int*) ((int) &io_LeftButtonClicked) != 0 && s3.has_active_item_slots == 0 && s1.v38 != 0
					) {
						if (s1.v3c == 0 && s2.v4c == 0) {
							io_FormatTextBuffer((int) buffers.second_status_buffer, 0xee, trade_building);
							d2_ShowStatusBanner((int) buffers.second_status_buffer);
						}
						else {
							d2_ClearSelectedControl();
							if (gm_RandomFloat01() < 0.25f) {
								ob_TransportFromLager(
									*(int*) (*(int*) ADDR_775318 + 4),
									storage_object,
									trade_building,
									s1.v3c,
									(int) gm_EntitySlotTable +
										(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot)) * 0x21c,
									s2.production_bonus,
									s1.trade_town_index,
									modeFlags
								);
							}
							else {
								ob_TransportFromLager(
									*(int*) (*(int*) ADDR_775318 + 4),
									storage_object,
									trade_building,
									s1.v3c,
									(int) gm_EntitySlotTable +
										(int) (*(unsigned short*) ((int) &gm_LocalPlayerSlot)) * 0x21c,
									1.0f,
									s1.trade_town_index,
									modeFlags
								);
							}
							for (idx = ((int) d2_InventoryItemButtons); idx < ((int) &d2_ScrollbarDownButtonId);
								 idx += 8) {
								if (*(int*) (idx + 4) == 0) {
									continue;
								}
								d2_SetElementValue(*(int*) idx, 0, 0, 0);
							}
							io_ClearInputState();
						}
					}
					else if (
						*(int*) ((int) &d2_DialogButtonAction) != -1 && s3.has_active_item_slots != 0 &&
						*(int*) ((int) &io_LeftButtonPressed) != 0
					) {
						/* 0x5bc700: bind the current row to its slot and lay its rows out */
						v20 = 0;
						for (i = 0; i < 16; i++) {
							if (entity_slots[i].entity_ptr != 0 &&
								entity_slots[i].entity_control_id == *(int*) ((int) &d2_CurrentElementId)) {
								if ((*(char*) (entity_slots[i].entity_ptr + 0x20) & 1) != 0) {
									d2_ShowStatusBanner((int) txt_TextEntries[TXT_TRADE_INVENTORY_BANNER]);
								}
								else {
									entity_slots[i].is_selected = 1;
									v20 = entity_slots[i].entity_ptr;
								}
								break;
							}
						}
						for (idx = 0; v20 != 0 && idx < 6; idx++) {
							int slot;

							h = gm_QueryEntities(*(int*) (v20 + 0x14), 1, 0, 0x1dd);
							if ((int) d2_InventoryItemButtons[idx].item == 0) {
								continue;
							}
							slot = (*(unsigned short*) (int) d2_InventoryItemButtons[idx].item);
							j = d2_GetControlValue(d2_InventoryItemButtons[idx].btn);
							if (j == 0) {
								continue;
							}
							if (s1.v40 != 0) {
								if (s3.is_building_kind_10 != 0) {
									s4.v84 = gm_GetSeasonPrice(slot, s1.trade_town_index) * 0.9;
								}
								else {
									s4.v84 = gm_GetSeasonPrice(slot, s1.trade_town_index) *
											 *(float*) (trade_building + 0x49);
								}
							}
							else {
								s4.v84 = 0.0f;
							}
							j = gm_eval_SlotVoll((int) h, slot, j);
							if (j == 0) {
								continue;
							}
							cm_SendSellObjekt(
								h->entity_id.s32,
								*(int*) (*(int*) ADDR_775318 + 4),
								slot,
								j,
								s1.trade_town_index,
								(s4.v84)
							);
							d2_SetElementValue(d2_InventoryItemButtons[idx].btn, 0, 0x64, 0);
						}
					}
				}
			l_5bc1d7:
				/* 0x5bc1d7: the selection table decides between layout and overlay */
				if (*(int*) ((int) &d2_HoveredWindow) != ((int*) ADDR_1038148)[panel_form_id * 0xaf] ||
					s2.has_cart_selection == 0 || *(int*) ((int) &io_LeftButtonPressed) == 0) {
					goto l_5bcb2a;
				}
				if (s1.v40 == 0 && s2.v4c == 0) {
					goto l_5bcacf;
				}
				s3.sale_multiplier = 1.0f;
				if (gm_RandomFloat01() < 0.25f) {
					s3.sale_multiplier = s2.production_bonus;
				}
				v24 = (int) entity_slots;
				v1c = 0x10;
			l_5bc253:
				idx = *(int*) v24;
				if (idx == 0 || (*(char*) (idx + 0x20) & 1) != 0) {
					goto l_5bcab6;
				}
				s4.v98 = (int) gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
				v30 = (int) (((TRADE_INVENTORY_ENTITY_SLOT*) v24)->item_control_ids);
				v20 = 3;
			l_5bc295:
				j = *(int*) v30;
				if (j == -1) {
					goto l_5bca98;
				}
				idx = 1;
				slot_value = *(int*) (*(int*) ((int) &d2_Controls) + j * 0x2f4 + 8) - 0xdf;
				if (s1.v40 != 0) {
					if (s3.is_building_kind_10 != 0) {
						unit_price = (int) (gm_GetSeasonPrice(slot_value, s1.trade_town_index) * 0.9);
					}
					else {
						unit_price = (int) (gm_GetSeasonPrice(slot_value, s1.trade_town_index) *
											*(float*) (trade_building + 0x49));
					}
					if (modeFlags == 2 || modeFlags == 4) {
						unit_price = (int) gm_GetSeasonPrice(slot_value, (*(unsigned char*) (trade_building + 0x65)));
					}
				}
				else {
					unit_price = 0;
				}
				if (s1.item_filter_object != 0 &&
					gm_QueryEntities(*(int*) (s1.item_filter_object + 0x14), 1, 0, slot_value) == 0) {
					idx = 0;
				}
				j = d2_GetControlValue(*(int*) v30);
				if (idx != 0) {
					if (j > 0) {
						sold = gm_eval_SlotVoll(storage_object, slot_value, j);
						v28_fl = (float) (sold * unit_price);
						j = gm_ConvertUnitsToAmount(1, *(unsigned char*) &gm_ActiveTownIndex);
						if ((int) (v28_fl * s3.sale_multiplier - v28_fl) < j) {
							s3.sale_multiplier = 1.0f;
						}
						if (s4.market_stall_mode != 0) {
							if (d2_DispatchTutorialEvent(0x28, trade_building, 0, slot_value) == 0) {
								goto l_5bca98;
							}
							d2_DispatchTutorialInput(0x28, (char*) trade_building, 0, slot_value);
						}
						else if (s4.cart_management_mode != 0) {
							if (d2_DispatchTutorialEvent(0x26, trade_building, 0, slot_value) == 0) {
								goto l_5bca98;
							}
							d2_DispatchTutorialInput(0x26, (char*) trade_building, 0, slot_value);
						}
						if (sold > 0) {
							cm_SendSellObjekt(
								*(int*) (storage_object + 2),
								*(int*) (s4.v98 + 2),
								slot_value,
								sold,
								s1.trade_town_index,
								((float) unit_price * s3.sale_multiplier)
							);
						}
						if (s3.sale_multiplier != 1.0 && sold > 0) {
							io_FormatTextBuffer(
								(int) (dialog_workspace + 0x248),
								0xed,
								(int) (v28_fl * s3.sale_multiplier - v28_fl)
							);
							d2_ShowStatusBanner((int) (dialog_workspace + 0x248));
							sb_PlayVoice(0, (int) ADDR_68AED0, 1, 0x3f, 0x7f, 0, 0);
						}
						if (sold > 0) {
							d2_SetElementValue(*(int*) v30, 0, 0x64, 0);
						}
					}
				}
				else if (j > 0) {
					io_FormatTextBuffer((int) (dialog_workspace + 0x248), 0xeb, slot_value + slot_value + 0x9a8);
					d2_ShowModalMessageBox((int) (dialog_workspace + 0x248), 0x100);
				}
			l_5bca98:
				v30 += 4;
				if (--v20 != 0) {
					goto l_5bc295;
				}
			l_5bcab6:
				v24 += 0xf0;
				if (--v1c != 0) {
					goto l_5bc253;
				}
			l_5bcacf:
				ResetDisplayCounters();
				for (idx = ADDR_7796F0; idx < ADDR_7798B0; idx += 0x38) {
					if (*(int*) idx != -1) {
						d2_SetElementValue(*(int*) idx, 0, 0, 0);
					}
				}
				for (idx = ADDR_778DB0; idx < ADDR_779130; idx += 0x38) {
					if (*(int*) idx != -1) {
						d2_SetElementValue(*(int*) idx, 0, 0, 0);
					}
				}
				io_ClearInputState();
				goto l_5bcd16;

			l_5bcb2a:
				if (*(int*) ((int) &d2_HoveredWindow) == *(int*) ADDR_6ABB00 &&
					*(int*) ((int) &io_LeftButtonPressed) != 0 && s3.has_active_item_slots == 0 &&
					s2.has_cart_selection != 0 && (s1.v40 != 0 || s2.v4c != 0)) {
					/* 0x5bcb2a: the second overlay pass over the same selection row */
					row_a = (int) entity_slots;
					for (v28_i = 0x10; v28_i != 0; v28_i--, row_a += 0xf0) {
						idx = *(int*) row_a;
						if (idx == 0 || (*(char*) (idx + 0x20) & 1) != 0) {
							continue;
						}
						h = gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
						v30 = row_a + 0xd8;
						for (v1c = 3; v1c != 0; v1c--, v30 += 4) {
							j = *(int*) v30;
							if (j == -1) {
								continue;
							}
							slot_value = *(int*) (*(int*) ((int) &d2_Controls) + j * 0x2f4 + 8) - 0xdf;
							idx = 1;
							if (s1.item_filter_object != 0 &&
								gm_QueryEntities(*(int*) (s1.item_filter_object + 0x14), 1, 0, slot_value) == 0) {
								idx = 0;
							}
							i = d2_GetControlValue(j);
							if (idx == 0 || i <= 0) {
								continue;
							}
							i = gm_CheckInventoryCapacity(
								(char*) (((int) gm_EntitySlotTable) +
										 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
								slot_value,
								i
							);
							if (i <= 0) {
								continue;
							}
							cm_SendSellObjekt(
								*(int*) (((int) (gm_EntitySlotTable + 4)) +
										 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
								h->entity_id.s32,
								slot_value,
								i,
								s1.trade_town_index,
								0
							);
							d2_SetElementValue(j, 0, 0x64, 0);
						}
					}
					ResetDisplayCounters();
					for (idx = ADDR_7796F0; idx < ADDR_7798B0; idx += 0x38) {
						if (*(int*) idx != -1) {
							d2_SetElementValue(*(int*) idx, 0, 0, 0);
						}
					}
					for (idx = ADDR_778DB0; idx < ADDR_779130; idx += 0x38) {
						if (*(int*) idx != -1) {
							d2_SetElementValue(*(int*) idx, 0, 0, 0);
						}
					}
					io_ClearInputState();
				}

			l_5bcd16:
				/* 0x5bcd16: the selection flags of the panel row */
				if (s5.trade_control_id != -1) {
					if (s2.has_cart_selection == 0) {
						if (s1.v38 == 0) {
							goto l_dis;
						}
						if (s3.is_building_kind_10 != 0) {
							goto l_dis;
						}
						if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
							goto l_dis;
						}
					}
					else {
						if (s1.v38 == 0) {
							;
						}
						else {
							goto l_dis;
						}
					}
					*(int*) (*(int*) ((int) &d2_Controls) + s4.trade_control_offset + 0x5c) = 1;
					*(int*) (*(int*) ((int) &d2_Controls) + s4.trade_control_offset + 0x60) = 0;
					*(int*) (*(int*) ((int) &d2_Controls) + s4.trade_control_offset + 0x1d0) = 3;
					goto l_done;
				l_dis:
					*(int*) (*(int*) ((int) &d2_Controls) + s4.trade_control_offset + 0x5c) = 0;
					*(int*) (*(int*) ((int) &d2_Controls) + s4.trade_control_offset + 0x60) = 1;
				l_done:;
				}

				/* 0x5bcd9a: the dialog status of the current trade row */
				switch (*(int*) ((int) &d2_DialogButtonAction)) {
				case 0x527:
					if (d2_ShowModalMessageBox(*(int*) ADDR_14A5704, 0x101) != 0) {
						if (s1.v38 != 0) {
							if (s1.v40 == 0) {
								/* 0x5bcdeb: the owner rows of the two 0x38-stride tables */
								for (idx = ADDR_7796F0; idx < ADDR_7798B0; idx += 0x38) {
									if (*(int*) idx == -1) {
										continue;
									}
									j = d2_GetControlValue(*(int*) idx);
									if (j > 0) {
										cm_SendSellObjekt(
											-1,
											*(int*) (storage_object + 2),
											*(int*) (idx - 0x10),
											j,
											(gm_ActiveTownIndex),
											0
										);
										d2_SetElementValue(*(int*) idx, 0, *(int*) (idx + 0x20), 0);
									}
									else if (j < 0) {
										cm_RequestClearLagerslot(*(int*) (storage_object + 2), *(int*) (idx - 0x10));
									}
								}
								for (idx = ADDR_778DB0; idx < ADDR_779130; idx += 0x38) {
									if (*(int*) idx == -1) {
										continue;
									}
									j = d2_GetControlValue(*(int*) idx);
									if (j > 0) {
										cm_SendSellObjekt(
											-1,
											*(int*) (storage_object + 2),
											*(int*) (idx - 0x10),
											j,
											(gm_ActiveTownIndex),
											0
										);
										d2_SetElementValue(*(int*) idx, 0, *(int*) (idx + 0x20), 0);
									}
									else if (j < 0) {
										cm_RequestClearLagerslot(*(int*) (storage_object + 2), *(int*) (idx - 0x10));
									}
								}
							}
						}
						else if (s2.has_cart_selection != 0) {
							/* 0x5bceb8: the three owned rows of every filled slot */
							v24 = 0;
							row_b = (int) entity_slots;
							do {
								idx = *(int*) row_b;
								if (idx != 0) {
									h = gm_QueryEntities(*(int*) (idx + 0x14), 1, 0, 0x1dd);
									v30 = row_b + 0xd8;
									for (v1c = 3; v1c != 0; v1c--, v30 += 4) {
										j = *(int*) v30;
										if (j == -1) {
											continue;
										}
										slot_value = *(int*) (*(int*) ((int) &d2_Controls) + j * 0x2f4 + 8) - 0xdf;
										i = d2_GetControlValue(j);
										if (i <= 0) {
											continue;
										}
										cm_SendSellObjekt(-1, h->entity_id.s32, slot_value, i, (gm_ActiveTownIndex), 0);
										d2_SetElementValue(j, 0, stats.quantity[v24], 0);
									}
								}
								v24++;
								row_b += 0xf0;
							} while (v24 < 0x10);
						}
					}
					break;
				case 2:
				l_5bcf9f:
					/* 0x5bcf9f: the row record of the transport dialog */
					if (*(int*) ((int) &d2_CurrentElementId) == s4.destination_button_id) {
						memset(dialog_workspace, 0, 0x50);
						*(int*) (dialog_workspace + 4) = 0x400;
						*(int*) (dialog_workspace + 0x10) = 0;
						*(int*) (dialog_workspace + 0xc) = 0x40000001;
						*(int*) (dialog_workspace + 8) = 0xf07d7fb0;
						d2_SetFormVisibility(panel_form_id, 0);
						j = 0;
						for (i = 0; i < 16; i++) {
							if (entity_slots[i].entity_ptr != 0 && entity_slots[i].is_selected != 0) {
								((int*) buffers.selected_entity_list)[j] = entity_slots[i].entity_ptr;
								j++;
							}
						}
						io_FormatTextBuffer((int) (dialog_workspace + 0x148), 0xce, j, 0xc10);
						idx = d2_RunCityScrollMapDialog(
							0x11,
							(int) dialog_workspace,
							(int) (dialog_workspace + 0x148),
							0,
							0
						);
						if (idx != 0 && idx != buildingArg) {
							v10 = 0;
							if (gm_CheckEntityType(idx) == 0 && gm_CheckEntityType(buildingArg) == 0) {
								/* 0x5bd0a1: sum the row heights of every slot for this dialog */
								for (v1c = 0; v1c < 16; v1c++) {
									if (entity_slots[v1c].entity_ptr == 0 || entity_slots[v1c].is_selected == 0) {
										continue;
									}
									if (*(char*) idx == 0x47 && *(short*) entity_slots[v1c].entity_ptr != 0x136) {
										io_FormatTextBuffer((int) (dialog_workspace + 0x148), 0xe9);
										d2_ShowModalMessageBox((int) (dialog_workspace + 0x148), 0x100);
										continue;
									}
									if (*(int*) ((int) &d2_VisitedBuilding) != 0 ||
										*(int*) ((int) &d2_InteriorBuilding) != 0) {
										i = (*(unsigned char*) (*(int*) ((int) &d2_VisitedBuilding) != 0
																	? *(int*) ((int) &d2_VisitedBuilding)
																	: *(int*) ((int) &d2_InteriorBuilding)));
										i = *(int*) ((int) &lpGebaeudePROT) + i * 0x24d;
										if (*(char*) i == 0x1e || *(char*) i == 0x1d) {
											goto l_5bd135;
										}
									}
									d3snd_PlayWorkerOrderVoice();
								l_5bd135:
									cm_CompleteAction0x0f(entity_slots[v1c].entity_ptr);
									v10 += cm_DispatchCartTransfer(
										(*(unsigned short*) ((int) &gm_LocalPlayerSlot)),
										entity_slots[v1c].entity_ptr,
										buildingArg,
										idx
									);
								}
							}
							else {
								/* 0x5bd177: the same sum over a non-dialog entity list */
								for (j = 0; j < 16; j++) {
									if (entity_slots[j].entity_ptr == 0 || entity_slots[j].is_selected == 0) {
										continue;
									}
									if (*(char*) idx == 0x47 && *(short*) entity_slots[j].entity_ptr != 0x136) {
										io_FormatTextBuffer((int) (dialog_workspace + 0x148), 0xe9);
										d2_ShowModalMessageBox((int) (dialog_workspace + 0x148), 0x100);
										continue;
									}
									if (*(int*) ((int) &d2_VisitedBuilding) != 0 ||
										*(int*) ((int) &d2_InteriorBuilding) != 0) {
										i = (*(unsigned char*) (*(int*) ((int) &d2_VisitedBuilding) != 0
																	? *(int*) ((int) &d2_VisitedBuilding)
																	: *(int*) ((int) &d2_InteriorBuilding)));
										i = *(int*) ((int) &lpGebaeudePROT) + i * 0x24d;
										if (*(char*) i == 0x1e || *(char*) i == 0x1d) {
											goto l_5bd207;
										}
									}
									d3snd_PlayWorkerOrderVoice();
								l_5bd207:
									cm_CompleteAction0x0f(entity_slots[j].entity_ptr);
									v10 += cm_DispatchCartTransfer(
										(*(unsigned short*) ((int) &gm_LocalPlayerSlot)),
										entity_slots[j].entity_ptr,
										buildingArg,
										idx
									);
								}
							}

							if (v10 > 0) {
								io_FormatTextBuffer((int) (dialog_workspace + 0x148), 0xe3, v10);
								d2_ShowStatusBanner((int) (dialog_workspace + 0x148));
							}
						}
						d2_SetFormVisibility(panel_form_id, 1);
					}
					/* 0x5bd27c: the selected row, routed by the dialog that owns it */
					else if (
						*(int*) ((int) &d2_CurrentElementId) == s2.repair_button_id &&
						(*(unsigned char*) ((int) &gm_ClientModeFlags) & 0x80) == 0
					) {
						/* 0x5bd295: weighted height of every filled slot */
						int max_loss = 0;

						v24 = 0;
						v20 = 0;
						e = entity_slots;
						v1c = 0x10;
						do {
							int ent = e->entity_ptr;
							if (ent != 0 && e->is_selected != 0) {
								repair_price =
									eval_ObjektPreis2Credits(*(unsigned short*) ent, 0x64) * *(float*) ADDR_665EE8;
								s4.v98 = 0x64 - *(unsigned char*) (ent + 0x12);
								if (s4.v98 > max_loss) {
									max_loss = s4.v98;
								}
								v20 = (int) (s4.v98 * repair_price + v20);
								v24++;
							}
							e++;
						} while (--v1c != 0);
						if (v24 != 0) {
							/* 0x5bd32c: the 0x7f4c00 box record and its text */
							memcpy(&panel.repair_time_start, &gm_GameTime, 14);
							gm_AddTime((int) &panel.repair_time_start, 0, max_loss * 4, 0);
							gm_PackGameTime((int) &panel.repair_time_start, (int) &panel.packed_repair_time);
							io_FormatTextBuffer(
								(int) (dialog_workspace + 0x348),
								0xdd,
								v20,
								v24,
								(int) ((signed char*) &panel.packed_repair_time)[0],
								(int) ((signed char*) &panel.packed_repair_time)[1],
								(int) *(short*) ((char*) &panel.packed_repair_time + 2)
							);
							if (d2_ShowModalMessageBox((int) (dialog_workspace + 0x348), 0x101) != 0 &&
								gm_CheckEntityStock(
									((int) gm_EntitySlotTable + *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
									v20,
									gm_ActiveTownIndex
								) != 0) {
								cm_RequestMoveCredits(
									-1,
									*(int*) (((int) (gm_EntitySlotTable + 4)) +
											 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c),
									s1.trade_town_index,
									v20
								);
								/* 0x5bd440: one 0x500bb0 row box per filled slot */
								e = entity_slots;
								v1c = 0x10;
								do {
									idx = e->entity_ptr;
									if (idx != 0 && e->is_selected != 0) {
										memset(dialog_workspace + 0x50, 0, 0xf8);
										dialog_workspace[0x54] = 0x10;
										dialog_workspace[0x86] = 1;
										*(int*) (dialog_workspace + 0x58) =
											*(int*) (((int) (gm_EntitySlotTable + 4)) +
													 *(unsigned short*) ((int) &gm_LocalPlayerSlot) * 0x21c);
										*(int*) (dialog_workspace + 0x5c) = *(int*) ((char*) buildingArg + 1);
										memcpy(dialog_workspace + 0x78, &gm_GameTime, 14);
										gm_AddTime((int) (dialog_workspace + 0x78), 0, 0, 0xa);
										*(int*) (dialog_workspace + 0xa8) = *(int*) (idx + 2);
										*(int*) (dialog_workspace + 0xb4) = 4;
										*(int*) (dialog_workspace + 0xd4) = 1;
										*(int*) (dialog_workspace + 0xac) = 0x64 - *(unsigned char*) (idx + 0x12);
										cm_SendCopyEntityData((int) (dialog_workspace + 0x50));
									}
									e++;
								} while (--v1c != 0);
							}
						}
					}
					else if (
						*(int*) ((int) &d2_CurrentElementId) == s4.new_cart_button_id &&
						(*(unsigned char*) ((int) &gm_ClientModeFlags) & 0x80) == 0
					) {
						/* 0x5bd550: the slot list of the owning dialog is redrawn */
						d2_SetFormVisibility(panel_form_id, 0);
						d2_ShowNewCartDialog(trade_building);
						d2_SetFormVisibility(panel_form_id, 1);
						if (s4.storage_prototype != 0) {
							if (*(unsigned char*) s4.storage_prototype == 5) {
								s1.v38 = d2_SyncWareProduktionSlotGrid(trade_building, storage_object);
								d2_RefreshWorkshopInventoryGrids(panel_form_id, 1, 1, trade_building);
							}
							else if (*(unsigned char*) s4.storage_prototype == 0x11) {
								s1.v38 = d2_SyncProduktionSlotGrid(trade_building, storage_object);
								d2_DrawProduktionSlotGrid(panel_form_id, 1, 1, trade_building, (short*) storage_object);
							}
						}
					}
					else if (
						*(int*) ((int) &d2_CurrentElementId) == s2.sell_button_id &&
						(*(unsigned char*) ((int) &gm_ClientModeFlags) & 0x80) == 0
					) {
						/* 0x5bd5e7: every filled slot of the panel as a pointer list */
						i = 0;
						for (j = 0; j < 16; j++) {
							if (i >= 0x20) {
								break;
							}
							if (entity_slots[j].entity_ptr != 0 && entity_slots[j].is_selected != 0) {
								((int*) (dialog_workspace + 0x448))[i] = entity_slots[j].entity_ptr;
								i++;
							}
						}
						d2_SellObjectsDialog(i, (int) (dialog_workspace + 0x448));
					}
				}

				/* 0x5bd632: release the dialog selection and hand the panel back */
				if (*(short*) (trade_building + 0x27) != *(short*) ((int) &gm_LocalPlayerSlot)) {
					if (s2.repair_button_id != -1) {
						d2_SetSlotVisibility(s2.repair_button_id, 0);
					}
					if (s4.new_cart_button_id != -1) {
						d2_SetSlotVisibility(s4.new_cart_button_id, 0);
					}
					if (s2.sell_button_id != -1) {
						d2_SetSlotVisibility(s2.sell_button_id, 0);
					}
				}
				if (d2_GetControlValue(s4.option_control_id) != 0) {
					d2_SetSlotVisibility(*(int*) (((int) d2_WindowElementIdView) + *(int*) ADDR_6ABB00 * 0x3cc), 1);
					d2_SetForm(panel_form_id, 2);
					d2_SetSlotVisibility(
						*(int*) (((int) d2_WindowElementIdView) + *(int*) ((int) &d2_CurrentWindowId) * 0x3cc),
						0
					);
				}
				else {
					d2_SetSlotVisibility(*(int*) (((int) d2_WindowElementIdView) + *(int*) ADDR_6ABB00 * 0x3cc), 0);
					d2_SetForm(panel_form_id, 2);
					d2_SetSlotVisibility(
						*(int*) (((int) d2_WindowElementIdView) + *(int*) ((int) &d2_CurrentWindowId) * 0x3cc),
						1
					);
				}
				if (s1.v3c != 0 && s1.v38 != 0) {
					d2_CalcTradeCartCost(trade_building, s2.production_bonus, modeFlags);
				}
				else {
					*(int*) ADDR_774698 = 0;
				}
			} while (main_RunFrameLoop((int) d2_RunTradeInventoryPanel, 0x657c7) != 0);
			d2_CloseInventoryPanel();
			ResetDisplayCounters();
			d2_DestroyForm(panel_form_id);
			*(int*) ADDR_774698 = 0;
			if (s4.market_stall_mode != 0) {
				d2_DestroyForm(vA4);
				*(int*) ((int) &sv_SelectedBuilding) = s4.v88;
			}
			d2_DispatchTutorialInput(0x23, (char*) 0, 1, 0);
			return 0;
		}
	}
}
#endif
