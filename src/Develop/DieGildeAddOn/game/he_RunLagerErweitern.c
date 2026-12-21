#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char* cm_PacketDeltaBase;

int gm_CompareGameTime(void* first_time, char* second_time);
void gm_AddTime(void*, int, int, int);
int gm_ResolveEntityById(void**, void**, void**, int);
void ReportClientMessage(const char*);
void he_FreeAction(char*);
void cm_BeginPacketFieldDelta(char*, int);
int cm_AppendPacketFieldValue(unsigned char, unsigned char, int, void*);
void cm_RequestChangeAttribute(void);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
int gm_FindBuildingOwner(int);
int gm_FindBuildingPrimarySlot(void*);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
/* ADDRESS: GOLD 0x00557dc0 */
/* ADDRESS: GOLDTL 0x0055ffe0 */
/* ADDRESS: GOLDDETL 0x005461b0 */
/* ADDRESS: GOLDDE 0x00557b70 */
void he_RunLagerErweitern(char* action)
{
	char* next_update_time;
	char buf[1024];
	int warehouse_object_and_quantity[2];
	BUILDING_RECORD* warehouse_building;
	char* building_owner;
	int primary_slot_object;
	int message_id;
	int recipient_entity_id;
	int building_entity_id;
	int primary_slot_entity_id;

	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
		return;
	case 1:
		next_update_time = action + 0x52;
		break;
	case 0xfffffffe:
	case 0xffffffff:
		he_FreeAction(action);
		return;
	default:
		return;
	}
	if (gm_CompareGameTime(next_update_time, (char*) &gm_GameTime) >= 0) {
		return;
	}
	warehouse_object_and_quantity[1] = 1;
	gm_ResolveEntityById(0, (void**) warehouse_object_and_quantity, 0, *(unsigned int*) (action + 0xac));
	if (warehouse_object_and_quantity[0]) {
		cm_BeginPacketFieldDelta(
			(char*) warehouse_object_and_quantity[0],
			*(int*) ((char*) warehouse_object_and_quantity[0] + 2)
		);
		cm_AppendPacketFieldValue(
			4,
			1,
			(warehouse_object_and_quantity[0] - (int) cm_PacketDeltaBase) + 0xe,
			&warehouse_object_and_quantity[1]
		);
		cm_RequestChangeAttribute();
		if (--((HE_ACTION_RECORD*) action)->f_b0 <= 0) {
			message_id = 0x606;
			warehouse_building = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
			if (warehouse_building) {
				building_owner = (char*) gm_FindBuildingOwner((int) warehouse_building);
				if (building_owner != 0 && (((ENTITY_SLOT*) building_owner)->f_1b4.u8 & 1)) {
					message_id = 0x60b;
				}
				primary_slot_object = gm_FindBuildingPrimarySlot(warehouse_building);
				io_FormatTextBuffer(buf, 0x1bbb, warehouse_building);

				if (primary_slot_object) {
					primary_slot_entity_id = ((OBJECT_INSTANCE*) primary_slot_object)->entity_id.s32;
					building_entity_id = warehouse_building->entity_id.s32;
					recipient_entity_id = *(int*) (gm_EntityIdField + (((HE_ACTION_RECORD*) action)->house) * 0x21c);
					he_MessageBoxQuickjump(
						recipient_entity_id,
						-1,
						buf,
						0,
						message_id,
						building_entity_id,
						primary_slot_entity_id,
						0,
						0
					);
				}
				else {
					building_entity_id = warehouse_building->entity_id.s32;
					recipient_entity_id = *(int*) (gm_EntityIdField + (((HE_ACTION_RECORD*) action)->house) * 0x21c);
					he_MessageBoxQuickjump(recipient_entity_id, -1, buf, 0, message_id, building_entity_id, -1, 0, 0);
				}
				he_FreeAction(action);
				return;
			}
		}
		else {
			*(pos14_7f4c00*) next_update_time = gm_GameTime;
			gm_AddTime(next_update_time, 0, 0xf, 0);
			return;
		}
	}
	else {
		ReportClientMessage("he_RunLagerErweitern():Wrong LagerID...");
		he_FreeAction(action);
		return;
	}
	he_FreeAction(action);
}
