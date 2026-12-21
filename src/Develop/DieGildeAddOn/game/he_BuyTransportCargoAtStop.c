#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct Slots {
	int v[0x2d];
	char* obj;
} Slots;
/* SIZE 0xb8 */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/vfs/vfs.h"
extern unsigned char* lpGebaeudePROT;
extern char gm_TownTable[];
extern unsigned char gm_ActiveTownIndex;

int* gm_GetChainNodeAtIndex(int, int);
char* gm_ResolveParentEntity(char*);
char* gm_SearchTable67(int);
int gm_CollectBuildingStock(char*, Slots*, int);
int gm_CalcEntityInventoryStats(char*, Slots*);
char* gm_FindCityItemHolder(int);
char* gm_QueryEntities(int, int, int, ...);
int gm_GetMsgField(char*, char*);
int gm_eval_SlotVoll(char*, int, int);
float gm_GetSeasonPrice(int, unsigned char);
int gm_GetSeasonTreasury(char*, char);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);

/* ADDRESS: GOLD 0x004bfc60 */
/* ADDRESS: GOLDTL 0x004c0460 */
/* ADDRESS: GOLDDETL 0x004adfe0 */
/* ADDRESS: GOLDDE 0x004bfc60 */
void he_BuyTransportCargoAtStop(OBJECT_INSTANCE* transport, char town_index)
{
	int* cargo_order;
	BUILDING_RECORD* stop_building;
	char* transport_owner;
	int orders_remaining;
	BUILDING_PROTOTYPE* building_prototype;
	Slots building_stock = {0};
	Slots transport_inventory = {0};
	char name[0x80];
	char text[0x400];
	char* stock_container;
	char* stock_item;
	int available_quantity;
	int fitting_quantity;
	int unit_price;
	int* route_stop;

	if (transport->route_points.s32 == 0) {
		return;
	}
	route_stop = gm_GetChainNodeAtIndex(transport->route_points.s32, transport->transport_route_index.s32);
	transport_owner = gm_ResolveParentEntity((char*) transport);
	stop_building = (BUILDING_RECORD*) gm_SearchTable67(route_stop[1]);
	if (stop_building == 0) {
		return;
	}
	building_prototype = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[stop_building->type.u8];
	if (building_prototype->category != 10 && building_prototype->category != 0x1c) {
		if (gm_CollectBuildingStock((char*) stop_building, &building_stock, 0) == 0) {
			return;
		}
	}
	if (gm_CalcEntityInventoryStats((char*) transport, &transport_inventory) == 0) {
		return;
	}
	for (orders_remaining = 3, cargo_order = route_stop + 2; orders_remaining != 0;
		 orders_remaining--, cargo_order += 2) {
		if (cargo_order[0] == 0) {
			continue;
		}
		unit_price = 0;
		if (building_prototype->category == 10) {
			stock_container = gm_FindCityItemHolder(cargo_order[0]);
		}
		else if (building_prototype->category == 0x1c) {
			stock_container = gm_QueryEntities(stop_building->object_list_head.s32, 2, 0, 0x1dc, 6);
		}
		else {
			stock_container = building_stock.obj;
		}
		stock_item = gm_QueryEntities(*(int*) (stock_container + 0x14), 1, 0, cargo_order[0]);
		if (stock_item == 0) {
			continue;
		}
		available_quantity = cargo_order[1];
		if (available_quantity >= gm_GetMsgField(stock_container, stock_item)) {
			available_quantity = gm_GetMsgField(stock_container, stock_item);
		}
		fitting_quantity = gm_eval_SlotVoll(transport_inventory.obj, cargo_order[0], available_quantity);
		if (stop_building->slot_index.s16 != ((ENTITY_SLOT*) transport_owner)->entity_index.s16) {
			if (building_prototype->category == 10) {
				unit_price = (gm_GetSeasonPrice(((OBJECT_INSTANCE*) stock_item)->type.u16, gm_ActiveTownIndex) * 1.1f);
			}
			else if (building_prototype->category == 0x1c) {
				unit_price =
					(gm_GetSeasonPrice(((OBJECT_INSTANCE*) stock_item)->type.u16, stop_building->f_65.c) * 1.1f);
			}
			else {
				unit_price =
					(gm_GetSeasonPrice(((OBJECT_INSTANCE*) stock_item)->type.u16, gm_ActiveTownIndex) *
					 stop_building->trade_price_multiplier.f32);
			}
		}
		if (fitting_quantity > 0) {
			if (gm_GetSeasonTreasury(transport_owner, town_index) < fitting_quantity * unit_price) {
				txt_GetCitySelectInfo(gm_TownTable + town_index * 756, name);
				io_FormatTextBuffer(text, 0x42f0, name, 0xc14, name, town_index);
				he_PostEntityMessage(((ENTITY_SLOT*) transport_owner)->entity_id.s32, -1, text, 0, 0x5ef, "");
			}
			cm_SendSellObjekt(
				*(int*) (transport_inventory.obj + 2),
				*(int*) (stock_container + 2),
				cargo_order[0],
				fitting_quantity,
				town_index,
				unit_price
			);
		}
	}
}
