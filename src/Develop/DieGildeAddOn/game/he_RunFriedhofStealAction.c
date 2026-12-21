#include <string.h>

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
char* gm_LookupEntityRecordById(int);
int gm_GetEntityRelation(int, int);
char* gm_QueryEntities();
char* gm_FindBuildingPrimarySlot(char*);
char* gm_NextEntityQueryMatch(void);
unsigned short gm_RandomMod(int);
float gm_GetSeasonPrice(int, unsigned char);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00561600 */
/* ADDRESS: GOLDDE 0x00572fd0 */
void he_RunFriedhofStealAction(char* action_record)
{
	char* building_primary_object;
	ENTITY_SLOT* target_entity;
	char* inventory_items[32];
	char message[0x400];
	BUILDING_RECORD* target_home_building;
	char* inventory_container;
	char* inventory_item;
	char* selected_item;
	int inventory_item_count;

	switch (((HE_ACTION_RECORD*) action_record)->action_state) {
	case -2:
	case -1:
		he_FreeAction(action_record);
		return;
	case 0:
		break;
	default:
		return;
	}
	target_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action_record)->f_ac.s32);
	if (target_entity == 0 || (target_home_building = (BUILDING_RECORD*) target_entity->home_building.p) == 0 ||
		gm_GetEntityRelation(target_home_building->slot_index.u16, target_entity->entity_index.u16) > -26) {
		he_FreeAction(action_record);
		return;
	}
	inventory_container = gm_QueryEntities(target_home_building->object_list_head.s32, 2, 6, 0, 0x2a);
	if (inventory_container == 0) {
		inventory_container =
			gm_QueryEntities(target_home_building->object_list_head.s32, 2, 6, inventory_container, 0x116);
	}
	building_primary_object = gm_FindBuildingPrimarySlot((char*) target_home_building);
	if (inventory_container != 0) {
		inventory_item_count = 0;
		memset(inventory_items, 0, sizeof(inventory_items));
		for (inventory_item = gm_QueryEntities(((OBJECT_INSTANCE*) inventory_container)->children, 1, 5);
			 inventory_item != 0;
			 inventory_item = gm_NextEntityQueryMatch()) {
			inventory_items[inventory_item_count++] = inventory_item;
		}
		if (inventory_item_count != 0) {
			selected_item = inventory_items[gm_RandomMod(inventory_item_count)];
			if (selected_item != 0) {
				gm_GetSeasonPrice(*(unsigned short*) selected_item, gm_ActiveTownIndex);
				cm_SendSellObjekt(
					-1,
					((OBJECT_INSTANCE*) inventory_container)->entity_id.s32,
					*(unsigned short*) selected_item,
					1,
					gm_ActiveTownIndex,
					0
				);
				switch (main_GetLanguage()) {
				case 0:
				case 2:
					io_FormatTextBuffer(
						message,
						0x414b,
						0x229,
						target_entity->home_building.s32,
						*(unsigned short*) selected_item * 2 + 0x9a8
					);
					break;
				case 1:
					io_FormatTextBuffer(
						message,
						0x414b,
						0x229,
						*(unsigned short*) selected_item * 2 + 0x9a8,
						target_entity->home_building.s32
					);
					break;
				}
				he_MessageBoxQuickjump(
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action_record)->house].entity_id,
					-1,
					message,
					0,
					0x5f2,
					target_home_building->entity_id.s32,
					((OBJECT_INSTANCE*) building_primary_object)->entity_id.s32,
					0,
					"_NACHRICHTEN_FRIEDHOF_06"
				);
			}
		}
	}
	he_FreeAction(action_record);
}
