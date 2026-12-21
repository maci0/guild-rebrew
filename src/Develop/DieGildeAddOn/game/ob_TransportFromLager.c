#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_RollenKurz_s_01[];

extern double dbl_1_1;
#include "Develop/client_types.h"
extern Slot_778da0 d2_StockUiSlots[16];
extern Slot_778da0 d2_TradeCartUiSlots[8];
/*
 * Move the selected goods from the warehouse for every stock slot that covers
 * the requested amount, refresh the slot display and report the remainder.
 */

#include <stdlib.h>

extern char* g_entity_type_table;                   /* 0x00868050 */
#include "Develop/DieGildeAddOn/game/game_player.h" /* 0x00774970 */
extern unsigned char g_slot_table[];                /* 0x007f4ca0 */
extern float flt_1;                                 /* 0x006628a0 */
extern float flt_0_0;                               /* 0x006628a8 */
extern double dbl_1_0;                              /* 0x006629c8 */

unsigned short* gm_QueryEntities(int, int, ...);
void ReportClientMessage(const char*);
void cm_StepCommandQueue(void);
int d2_GetControlValue(int);
int gm_CheckInventoryCapacity(char*, int, int);
typedef struct STORAGE_SLOT STORAGE_SLOT;
int gm_GetFreeStorageSlotCapacity(STORAGE_SLOT* slot, int itemId, int maxAmount);
float gm_GetSeasonPrice(int id, unsigned char a);
int gm_CheckEntityStock(void*, int, int);
int gm_ConvertUnitsToAmount(int, int);
void d2_DispatchTutorialInput(int, int, int, int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void io_FormatTextBuffer(char*, int, int);
void d2_ShowStatusBanner(char*);
void sb_PlayVoice(int, char*, int, int, int, int, int);

/* ADDRESS: GOLDTL 0x005ba0e0 */
/* ADDRESS: GOLDDETL 0x0059c8e0 */
/* ADDRESS: GOLDDE 0x005ae9a0 */
int ob_TransportFromLager(
	int destination_entity_id,
	char* source_storage_record,
	char* market_building,
	int charge_for_goods,
	int destination_inventory,
	float production_bonus_factor,
	int market_index,
	int trade_flags
)
{
	int* trade_ui_slot;

	int destination_storage_slot;
	char* market_building_prototype;
	int one_currency_unit;
	char price_message[0x100];

	destination_storage_slot = 0;
	market_building_prototype = 0;
	if (market_building) {
		market_building_prototype = g_entity_type_table + (unsigned char) *market_building * 0x24d;
	}
	if (!destination_inventory) {
		destination_storage_slot = (int) gm_QueryEntities(0, 2, 7, 1, destination_entity_id);
		if (!destination_storage_slot) {
			ReportClientMessage("ob_TransportFromLager(): Could not find lager by id...");
			return 0;
		}
	}
	cm_BeginCommandSync();
	{
		int transfer_quantity;
		float unit_price;
		float quantity_float;
		float base_total_price;
		float inverse_bonus_factor;
		trade_ui_slot = (int*) &d2_TradeCartUiSlots;
		do {
			if (trade_ui_slot[4] != -1 && d2_GetControlValue(trade_ui_slot[4])) {
				transfer_quantity = d2_GetControlValue(trade_ui_slot[4]);
				if (!destination_inventory) {
					if (destination_storage_slot) {
						transfer_quantity = gm_GetFreeStorageSlotCapacity(
							(STORAGE_SLOT*) destination_storage_slot,
							*trade_ui_slot,
							transfer_quantity
						);
					}
				}
				else {
					transfer_quantity =
						gm_CheckInventoryCapacity((char*) destination_inventory, *trade_ui_slot, transfer_quantity);
				}
				if (transfer_quantity > 0) {
					if (charge_for_goods) {
						if (*market_building_prototype == '\n') {
							unit_price = gm_GetSeasonPrice(*trade_ui_slot, market_index) * *&dbl_1_1;
						}
						else {
							unit_price =
								gm_GetSeasonPrice(*trade_ui_slot, market_index) * *(float*) (market_building + 0x49);
						}
						if (trade_flags == 2 || trade_flags == 4) {
							unit_price = gm_GetSeasonPrice(*trade_ui_slot, market_building[0x65]);
						}
					}
					else {
						unit_price = 0.0f;
					}
					quantity_float = transfer_quantity;
					base_total_price = quantity_float * unit_price;
					inverse_bonus_factor = flt_1 / production_bonus_factor;
					if (gm_CheckEntityStock(
							g_slot_table + gm_LocalPlayerSlot * 0x21c,
							(inverse_bonus_factor * base_total_price),
							market_index
						) &&
						trade_ui_slot[0xc] >= 0) {
						one_currency_unit = gm_ConvertUnitsToAmount(1, market_index);
						if (abs((inverse_bonus_factor * quantity_float * unit_price - base_total_price)) <
							one_currency_unit) {
							production_bonus_factor = 1.0f;
						}
						if (trade_flags & 8) {
							if (destination_inventory) {
								if (!d2_DispatchTutorialEvent(0x29, (int) market_building, 0, *trade_ui_slot)) {
									goto next;
								}
								d2_DispatchTutorialInput(0x29, (int) market_building, 0, *trade_ui_slot);
							}
							else {
								if (!d2_DispatchTutorialEvent(0x27, (int) market_building, 0, *trade_ui_slot)) {
									goto next;
								}
								d2_DispatchTutorialInput(0x27, (int) market_building, 0, *trade_ui_slot);
							}
						}
						else if (trade_flags & 1) {
							if (destination_inventory) {
								if (!d2_DispatchTutorialEvent(0x2a, (int) market_building, 0, *trade_ui_slot)) {
									goto next;
								}
								d2_DispatchTutorialInput(0x2a, (int) market_building, 0, *trade_ui_slot);
							}
							else {
								if (!d2_DispatchTutorialEvent(0x25, (int) market_building, 0, *trade_ui_slot)) {
									goto next;
								}
								d2_DispatchTutorialInput(0x25, (int) market_building, 0, *trade_ui_slot);
							}
						}
						cm_SendSellObjekt(
							destination_entity_id,
							*(int*) (source_storage_record + 2),
							*trade_ui_slot,
							transfer_quantity,
							market_index,
							(unit_price / production_bonus_factor)
						);
						if (unit_price != flt_0_0 && production_bonus_factor != dbl_1_0) {
							io_FormatTextBuffer(
								price_message,
								0xec,
								(base_total_price * production_bonus_factor - base_total_price)
							);
							d2_ShowStatusBanner(price_message);
							sb_PlayVoice(0, (char*) &str_RollenKurz_s_01, 1, 0x3f, 0x7f, 0, 0);
						}
						d2_SetElementValue(
							trade_ui_slot[4],
							0,
							trade_ui_slot[0xc],
							d2_GetControlValue(trade_ui_slot[4]) - transfer_quantity,
							0
						);
					}
				}
			}
		next:
			trade_ui_slot += 0xe;
		} while ((int) trade_ui_slot < ((int) &d2_TradeCartUiSlots + 0x1c0));
		trade_ui_slot = (int*) &d2_StockUiSlots;
		do {
			if (trade_ui_slot[4] != -1 && d2_GetControlValue(trade_ui_slot[4])) {
				transfer_quantity = d2_GetControlValue(trade_ui_slot[4]);
				if (!destination_inventory) {
					transfer_quantity = gm_GetFreeStorageSlotCapacity(
						(STORAGE_SLOT*) destination_storage_slot,
						*trade_ui_slot,
						transfer_quantity
					);
				}
				else {
					transfer_quantity =
						gm_CheckInventoryCapacity((char*) destination_inventory, *trade_ui_slot, transfer_quantity);
				}
				if (transfer_quantity > 0) {
					if (charge_for_goods) {
						unit_price =
							gm_GetSeasonPrice(*trade_ui_slot, market_index) * *(float*) (market_building + 0x49);
					}
					else {
						unit_price = 0.0f;
					}
					quantity_float = transfer_quantity;
					base_total_price = quantity_float * unit_price;
					inverse_bonus_factor = flt_1 / production_bonus_factor;
					if (gm_CheckEntityStock(
							g_slot_table + gm_LocalPlayerSlot * 0x21c,
							(inverse_bonus_factor * base_total_price),
							market_index
						) &&
						trade_ui_slot[0xc] >= 0) {
						one_currency_unit = gm_ConvertUnitsToAmount(1, market_index);
						if (abs((inverse_bonus_factor * quantity_float * unit_price - base_total_price)) <
							one_currency_unit) {
							production_bonus_factor = 1.0f;
						}
						if (trade_flags & 8) {
							if (destination_inventory) {
								if (!d2_DispatchTutorialEvent(0x29, (int) market_building, 0, *trade_ui_slot)) {
									goto next2;
								}
								d2_DispatchTutorialInput(0x29, (int) market_building, 0, *trade_ui_slot);
							}
							else {
								if (!d2_DispatchTutorialEvent(0x27, (int) market_building, 0, *trade_ui_slot)) {
									goto next2;
								}
								d2_DispatchTutorialInput(0x27, (int) market_building, 0, *trade_ui_slot);
							}
						}
						else if (trade_flags & 1) {
							if (destination_inventory) {
								if (!d2_DispatchTutorialEvent(0x2a, (int) market_building, 0, *trade_ui_slot)) {
									goto next2;
								}
								d2_DispatchTutorialInput(0x2a, (int) market_building, 0, *trade_ui_slot);
							}
							else {
								if (!d2_DispatchTutorialEvent(0x25, (int) market_building, 0, *trade_ui_slot)) {
									goto next2;
								}
								d2_DispatchTutorialInput(0x25, (int) market_building, 0, *trade_ui_slot);
							}
						}
						cm_SendSellObjekt(
							destination_entity_id,
							*(int*) (source_storage_record + 2),
							*trade_ui_slot,
							transfer_quantity,
							market_index,
							(unit_price / production_bonus_factor)
						);
						if (unit_price != flt_0_0 && production_bonus_factor != dbl_1_0) {
							io_FormatTextBuffer(
								price_message,
								0xec,
								(base_total_price * production_bonus_factor - base_total_price)
							);
							d2_ShowStatusBanner(price_message);
							sb_PlayVoice(0, (char*) &str_RollenKurz_s_01, 1, 0x3f, 0x7f, 0, 0);
						}
						d2_SetElementValue(
							trade_ui_slot[4],
							0,
							trade_ui_slot[0xc],
							d2_GetControlValue(trade_ui_slot[4]) - transfer_quantity,
							0
						);
					}
				}
			}
		next2:
			trade_ui_slot += 0xe;
		} while ((int) trade_ui_slot < ((int) &d2_StockUiSlots + 0x380));
	}
	cm_EndCommandSync();
	while (!cm_AreQueuedCommandsDone()) {
		cm_StepCommandQueue();
	}
	return 1;
}
