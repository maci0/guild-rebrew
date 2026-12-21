#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
extern char ai_ResourceRequests[];
extern char g_100b100[];
extern char str_cm_RequestSellObjekt_i_i_i_i_i_i[];
/* 0x21c-stride entity-table sweep from 0x7f4ca0 to 0x85a0a0: matches the
   record whose owner pointer equals the driver's, resolves its type row
   through 0x100e764/0x100e724 and reports the 0x39 event. */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
int gm_QueryEntities(int, int, int, int);
WEAPON_SPEC* gm_LookupWeaponSpec(int);
int gm_CheckBuildingCategoryForItem(void*, int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int sprintf(char*, char*, ...);

extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_100e724;
extern int g_100e764;
/* ADDRESS: GOLDTL 0x00489010 */
/* ADDRESS: GOLDDETL 0x00477ee0 */
/* ADDRESS: GOLDDE 0x00489a70 */
void ai_ArmMeisterWorkers(char* meister_entity, char* supply_slot)
{
	char buf[0x400];
	int worker_slot_index;
	ENTITY_SLOT* worker;
	OBJECT_INSTANCE* worker_item;
	char* request_row_cursor;
	char* equipment_id_cursor;
	char* selected_request;
	int request_index;
	int worker_item_type;
	int request_match_found;

	for (worker_slot_index = 0; worker_slot_index < 0x300; worker_slot_index++) {
		worker = (ENTITY_SLOT*) (gm_EntitySlotTable + worker_slot_index * 0x21c);
		if (worker->entity_index.u16 == 0xffff ||
			worker->home_building.p != ((ENTITY_SLOT*) meister_entity)->home_building.p || worker->role_id.c == 0 ||
			worker->character_instance.p == 0 ||
			*(int*) (worker->character_instance.p + 0x2c) != *(int*) (worker->home_building.p + 1)) {
			continue;
		}
		selected_request = 0;
		worker_item = (OBJECT_INSTANCE*) gm_QueryEntities(worker->linked_list_head, 1, 4, 0xc);
		if (worker_item == 0) {
			return;
		}
		request_match_found = 0;
		for (request_row_cursor = (char*) &g_100b100, equipment_id_cursor = (char*) &g_100e764; !request_match_found;
			 equipment_id_cursor += 4, request_row_cursor += 0x40) {
			if (*(int*) (equipment_id_cursor - 4) == 0 || *(int*) equipment_id_cursor == 0) {
				break;
			}
			worker_item_type = worker_item->type.u16;
			*(int*) (equipment_id_cursor - 4) = worker_item_type;
			if (worker_item_type != 0) {
				for (request_index = 0; !request_match_found && request_index < ai_ResourceRequestCount;
					 request_index++) {
					if (*(int*) ((int) &ai_ResourceRequests + request_index * 0x40) == *(int*) equipment_id_cursor) {
						selected_request = request_row_cursor;
						request_match_found = 1;
					}
				}
			}
		}
		if (!request_match_found) {
			for (request_row_cursor = (char*) &g_100b100, equipment_id_cursor = (char*) &g_100e724;
				 !request_match_found;
				 equipment_id_cursor += 4, request_row_cursor += 0x40) {
				if (*(int*) (equipment_id_cursor - 4) == 0 || *(int*) equipment_id_cursor == 0) {
					break;
				}
				worker_item_type = worker_item->type.u16;
				*(int*) (equipment_id_cursor - 4) = worker_item_type;
				if (worker_item_type != 0) {
					for (request_index = 0; !request_match_found && request_index < ai_ResourceRequestCount;
						 request_index++) {
						if (*(int*) ((int) &ai_ResourceRequests + request_index * 0x40) ==
							*(int*) equipment_id_cursor) {
							selected_request = request_row_cursor;
							request_match_found = 1;
						}
					}
				}
			}
		}
		if (selected_request != 0 && *(int*) (selected_request + 0x28) != 0 &&
			gm_LookupWeaponSpec(*(int*) selected_request) != 0 &&
			gm_CheckBuildingCategoryForItem(meister_entity, *(int*) selected_request) != 0) {
			sprintf(
				buf,
				"Meister %s bewaffnet %s mit %s",
				meister_entity + 0x30,
				((char*) worker) + 0x30,
				(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(int*) selected_request] + 1
			);
			sprintf(
				buf,
				(char*) &str_cm_RequestSellObjekt_i_i_i_i_i_i,
				worker->entity_id.s32,
				*(int*) (supply_slot + 2),
				*(int*) selected_request,
				1,
				gm_ActiveTownIndex,
				0
			);
			cm_SendSellObjekt(
				worker->entity_id.s32,
				*(int*) (supply_slot + 2),
				*(int*) selected_request,
				1,
				gm_ActiveTownIndex,
				0
			);
			*(int*) (selected_request + 0x28) = *(int*) (selected_request + 0x28) - 1;
		}
	}
}
