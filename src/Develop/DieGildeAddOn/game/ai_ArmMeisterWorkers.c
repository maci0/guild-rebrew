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
void cm_SendSellObjekt(int, int, int, int, char, int);
int sprintf(char*, char*, ...);

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_100e724;
extern int g_100e764;
extern char* lpObjektePROT;
/* ADDRESS: GOLDTL 0x00489010 */
/* ADDRESS: GOLDDE 0x00477ee0 */
void ai_ArmMeisterWorkers(char* meister, char* building)
{
	char buf[0x400];
	int worker_slot_index;
	ENTITY_SLOT* worker;
	OBJECT_INSTANCE* worker_item;
	char* a;
	char* b;
	char* weapon_request;
	int request_index;
	int worker_item_type;
	int done;

	for (worker_slot_index = 0; worker_slot_index < 0x300; worker_slot_index++) {
		worker = (ENTITY_SLOT*) (gm_EntitySlotTable + worker_slot_index * 0x21c);
		if (worker->entity_index.u16 == 0xffff ||
			worker->home_building.p != ((ENTITY_SLOT*) meister)->home_building.p || worker->role_id.c == 0 ||
			worker->f_184.p == 0 || *(int*) (worker->f_184.p + 0x2c) != *(int*) (worker->home_building.p + 1)) {
			continue;
		}
		weapon_request = 0;
		worker_item = (OBJECT_INSTANCE*) gm_QueryEntities(worker->linked_list_head, 1, 4, 0xc);
		if (worker_item == 0) {
			return;
		}
		done = 0;
		for (a = (char*) &g_100b100, b = (char*) &g_100e764; !done; b += 4, a += 0x40) {
			if (*(int*) (b - 4) == 0 || *(int*) b == 0) {
				break;
			}
			worker_item_type = worker_item->type.u16;
			*(int*) (b - 4) = worker_item_type;
			if (worker_item_type != 0) {
				for (request_index = 0; !done && request_index < ai_ResourceCount; request_index++) {
					if (*(int*) ((int) &ai_ResourceRequests + request_index * 0x40) == *(int*) b) {
						weapon_request = a;
						done = 1;
					}
				}
			}
		}
		if (!done) {
			for (a = (char*) &g_100b100, b = (char*) &g_100e724; !done; b += 4, a += 0x40) {
				if (*(int*) (b - 4) == 0 || *(int*) b == 0) {
					break;
				}
				worker_item_type = worker_item->type.u16;
				*(int*) (b - 4) = worker_item_type;
				if (worker_item_type != 0) {
					for (request_index = 0; !done && request_index < ai_ResourceCount; request_index++) {
						if (*(int*) ((int) &ai_ResourceRequests + request_index * 0x40) == *(int*) b) {
							weapon_request = a;
							done = 1;
						}
					}
				}
			}
		}
		if (weapon_request != 0 && *(int*) (weapon_request + 0x28) != 0 &&
			gm_LookupWeaponSpec(*(int*) weapon_request) != 0 &&
			gm_CheckBuildingCategoryForItem(meister, *(int*) weapon_request) != 0) {
			sprintf(
				buf,
				"Meister %s bewaffnet %s mit %s",
				meister + 0x30,
				((char*) worker) + 0x30,
				(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(int*) weapon_request] + 1
			);
			sprintf(
				buf,
				(char*) &str_cm_RequestSellObjekt_i_i_i_i_i_i,
				worker->entity_id.s32,
				*(int*) (building + 2),
				*(int*) weapon_request,
				1,
				gm_ActiveTownIndex,
				0
			);
			cm_SendSellObjekt(
				worker->entity_id.s32,
				*(int*) (building + 2),
				*(int*) weapon_request,
				1,
				gm_ActiveTownIndex,
				0
			);
			*(int*) (weapon_request + 0x28) = *(int*) (weapon_request + 0x28) - 1;
		}
	}
}
