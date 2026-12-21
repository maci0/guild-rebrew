#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct Slots {
	int v[0x2d];
	char* obj;
} Slots;
/* SIZE 0xb8 */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_1_1;

int* gm_GetChainNodeAtIndex(int, int);
char* gm_SearchTable67(int);
int gm_CollectBuildingStock(char*, Slots*, int);
int gm_CalcEntityInventoryStats(char*, Slots*);
char* gm_FindCityItemHolder(int);
char* gm_QueryEntities(int, int, int, ...);
int gm_GetMsgField(char*, char*);
int gm_eval_SlotVoll(char*, int, int);
float gm_GetSeasonPrice(int, unsigned char);
int gm_GetSeasonTreasury(char*, int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);

/* ADDRESS: GOLDTL 0x004c0240 */
/* ADDRESS: GOLDDETL 0x004addc0 */
/* ADDRESS: GOLDDE 0x004bfa40 */
void he_UnloadTransportCargoAtStop(OBJECT_INSTANCE* transport, int town_index)
{
	char* route_cursor;
	char* building_prototype;
	char* transport_owner;
	BUILDING_RECORD* stop_building;
	char* destination_container;
	char* cargo_item;
	int available_quantity;
	int fitting_quantity;
	int orders_remaining;
	int unit_price;
	Slots building_stock;
	Slots transport_inventory;

	if (transport->route_points.s32 == 0) {
		return;
	}
	route_cursor = (char*) gm_GetChainNodeAtIndex(transport->route_points.s32, transport->transport_route_index.s32);
	stop_building = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (route_cursor + 4));
	if (stop_building == 0) {
		return;
	}
	building_prototype = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[stop_building->type.u8];
	if ((((char) (((BUILDING_PROTOTYPE*) building_prototype)->category)) != 0xa &&
		 ((char) (((BUILDING_PROTOTYPE*) building_prototype)->category)) != 0x1c) &&
		gm_CollectBuildingStock((char*) stop_building, &building_stock, 0) == 0) {
		return;
	}
	transport_owner = (char*) gm_ResolveParentEntity((short*) transport);
	if (gm_CalcEntityInventoryStats((char*) transport, &transport_inventory) == 0) {
		return;
	}
	route_cursor += 0x20;
	for (orders_remaining = 3; orders_remaining != 0; orders_remaining--) {
		if (*(int*) route_cursor != 0) {
			if (((char) (((BUILDING_PROTOTYPE*) building_prototype)->category)) == 0xa) {
				destination_container = gm_FindCityItemHolder(*(int*) route_cursor);
			}
			else if (((char) (((BUILDING_PROTOTYPE*) building_prototype)->category)) == 0x1c) {
				destination_container = gm_QueryEntities(stop_building->object_list_head.s32, 2, 0, 0x1db, 6);
			}
			else {
				destination_container = building_stock.obj;
			}
			cargo_item = gm_QueryEntities(*(int*) (transport_inventory.obj + 0x14), 1, 0, *(int*) route_cursor);
			if (cargo_item != 0) {
				available_quantity = *(int*) (route_cursor + 4);
				if (!(available_quantity < gm_GetMsgField(transport_inventory.obj, cargo_item))) {
					available_quantity = gm_GetMsgField(transport_inventory.obj, cargo_item);
				}
				fitting_quantity = gm_eval_SlotVoll(destination_container, *(int*) route_cursor, available_quantity);
				if (fitting_quantity > 0) {
					unit_price = 0;
					if (stop_building->slot_index.u16 != ((ENTITY_SLOT*) transport_owner)->entity_index.u16) {
						if (((char) (((BUILDING_PROTOTYPE*) building_prototype)->category)) == 0xa) {
							unit_price =
								(gm_GetSeasonPrice(((OBJECT_INSTANCE*) cargo_item)->type.u16, gm_ActiveTownIndex) *
								 flt_1_1);
						}
						else {
							unit_price =
								(gm_GetSeasonPrice(((OBJECT_INSTANCE*) cargo_item)->type.u16, gm_ActiveTownIndex) *
								 stop_building->trade_price_multiplier.f32);
						}
					}
					if (gm_GetSeasonTreasury(transport_owner, town_index) >= unit_price * fitting_quantity) {
						cm_SendSellObjekt(
							*(int*) (destination_container + 2),
							*(int*) (transport_inventory.obj + 2),
							*(int*) route_cursor,
							fitting_quantity,
							town_index,
							unit_price
						);
					}
				}
			}
		}
		route_cursor += 8;
	}
}
