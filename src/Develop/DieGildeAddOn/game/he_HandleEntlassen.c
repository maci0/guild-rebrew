#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_EntityIdField[];
extern char str_Entlassen[];
extern char* cm_PacketDeltaBase;

ENTITY_SLOT* gm_LookupEntityRecordById(int a0);
void cm_BeginPacketFieldDelta(char* src, int id);
void cm_AppendCommandSyncField(int type, int count, int id, int* data);
int gm_GetEntityRelation(int row, int column);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);
int gm_FindFallbackPublicBuilding(char* entity, int* id, int* sub);
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
void he_FreeAction(int action);

/* ADDRESS: GOLD 0x0055de60 */
/* ADDRESS: GOLDTL 0x00566110 */
/* ADDRESS: GOLDDETL 0x0054c220 */
/* ADDRESS: GOLDDE 0x0055dbe0 */
void he_HandleEntlassen(int event)
{
	ENTITY_SLOT* ent;
	int cleared_home_or_relation_delta;
	int fallback_object_id;
	int relation_delta;
	int fallback_building_id;
	unsigned short building_owner_slot;

	cleared_home_or_relation_delta = 0;
	switch (((HE_ACTION_RECORD*) event)->action_state) {
	case 0:
		ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
		if (ent == 0 || ent->health.c == 0) {
			((HE_ACTION_RECORD*) event)->action_state = -1;
			return;
		}
		cleared_home_or_relation_delta = 0;
		if (ent->home_building.s32 != 0) {
			cm_BeginPacketFieldDelta((char*) ent, ent->entity_id.s32);
			cm_AppendCommandSyncField(
				4,
				1,
				(int) ent - (int) cm_PacketDeltaBase + 0x16c,
				&cleared_home_or_relation_delta
			);
			cm_SendSetAttribute();
			if (gm_GetEntityRelation(*(unsigned short*) (ent->home_building.s32 + 0x27), ent->entity_index.u16) >
				-0x1e) {
				cleared_home_or_relation_delta =
					-0x1e -
					gm_GetEntityRelation(*(unsigned short*) (ent->home_building.s32 + 0x27), ent->entity_index.u16);
			}
			building_owner_slot = *(unsigned short*) (ent->home_building.s32 + 0x27);
			relation_delta = cleared_home_or_relation_delta;
			cm_RequestCopyEntityData(
				*(int*) (building_owner_slot * 0x21c + (int) &gm_EntityIdField),
				ent->entity_id.s32,
				relation_delta,
				1
			);
		}
		cm_RequestChangePlayerHe(ent->entity_id.s32, 0, 0);
		cm_RequestCancelEntityEvent(ent->entity_id.s32);
		if (gm_FindFallbackPublicBuilding((char*) ent, &fallback_building_id, &fallback_object_id) != 0) {
			if (fallback_object_id != -1) {
				ch_StartMovement(
					ent->entity_id.s32,
					fallback_building_id,
					fallback_object_id,
					0,
					0,
					(char*) &str_Entlassen
				);
			}
			else {
				ch_StartMovement(ent->entity_id.s32, fallback_building_id, -1, 0, 1, (char*) &str_Entlassen);
			}
		}
		he_FreeAction(event);
		break;
	case -2:
	case -1:
		he_FreeAction(event);
		break;
	}
}
