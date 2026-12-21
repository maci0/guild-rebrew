#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
int cm_GetCommandStatus(int command_handle);
int cm_GetCommandResult(int slot_idx);
int gm_GetEntityTableEntry(int entity);
int cm_RequestTransferCurrencyNoKill(
	int destination_entity_id,
	int source_entity_id,
	unsigned char slot_kind,
	int amount
);
int gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
int ch_StartMovement(int who, int key, int target, int name, int mode, int text);
int gm_LookupEntityRecordById(int a0);
void gm_AddTime(int* p, int hours_to_add, int minutes_to_add, int seconds_to_add);
int gm_CompareGameTime(int first_time, int second_time);
int gm_EvalSkill3PrivilegeCheck(int a0, int a1, int a2);
int gm_HasActiveSpecialObject(int entity, int objId);
void gm_ModifyHealth(int id, int amount);
void io_FormatTextBuffer(char* buf, int id, ...);
void he_PostEntityMessage(int id, int message_arg, char* buf, int flags, int message_value, char* text);
int gm_TryRecordCrime(int law_index, int comparison_value, int actorId, int targetId, int locationId);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);
int he_DetectNearbyPatrolAction(int* query);
int he_StartHandlungSearch(int a0, int a1, int a2);
int cm_RequestLinkEvidence(int evidenceKey, int ownerId);
void cm_RequestKillSpieler(int entityId, int flag);
void he_FreeAction(int action);
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_NACHRICHTEN_HS_17[19];
extern char str_Pruegel[7];
/* ADDRESS: GOLDTL 0x00562ba0 */
/* ADDRESS: GOLDDETL 0x00548d70 */
/* ADDRESS: GOLD 0x0055a980 */
/* ADDRESS: GOLDDE 0x0055a730 */
void he_RunPruegel(int eventCursor)
{
	int eventBase;
	int pending_command_id;
	int command_result;
	int house_entity_entry;
	int destination_building;
	int hired_fighter;
	int target_entity;
	int target_building;
	int patrol_action;
	int patrol_entity;
	int privilege_result;
	int state;
	char targetType;
	char buf[1024];
	int patrolSearch[4];
	char privilegeLevel[4];
	char* actionTime;
	ENTITY_SLOT* actionHouseEntity;

	eventBase = eventCursor;
	state = *(int*) (eventCursor + 0x70);
	if (state > 0 && (*(int*) (eventCursor + 0xc8) == 0 || *(int*) (eventCursor + 0xc8) == -1)) {
		*(int*) (eventCursor + 0x70) = -2;
	}
	switch (*(int*) (eventCursor + 0x70)) {
	case 0:
		pending_command_id = *(int*) (eventBase + 0xcc);
		if (pending_command_id != -1 && cm_GetCommandStatus(pending_command_id) == 0) {
			return;
		}
		command_result = cm_GetCommandResult(*(int*) (eventBase + 0xcc));
		if (command_result != 0) {
			house_entity_entry =
				gm_GetEntityTableEntry(*(unsigned short*) (eventBase + 8) * 0x21c + (int) &gm_EntitySlotTable);
			if (house_entity_entry != 0) {
				*(int*) (house_entity_entry + 0x28) = *(int*) (house_entity_entry + 0x28) + *(int*) (eventBase + 0xd8);
			}
			*(int*) (eventBase + 0xc8) = *(int*) (command_result + 4);
			cm_RequestTransferCurrencyNoKill(
				-1,
				*(int*) (*(unsigned short*) (eventBase + 8) * 0x21c + (unsigned long) &gm_EntityIdField),
				*&gm_ActiveTownIndex,
				*(int*) (eventBase + 0xd8)
			);
			he_AssignActionSlot(0, 0, *(unsigned short*) command_result, (unsigned char*) eventBase);
			*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
			*(int*) (eventBase + 0xcc) = -1;
			return;
		}
		*(int*) (eventBase + 0x70) = -1;
		*(int*) (eventBase + 0xcc) = -1;
		return;
	case 1:
		destination_building = gm_StartFilteredEntitySearch(1, 1, *(int*) (eventBase + 0xd0));
		if (destination_building != 0) {
			*(int*) (eventBase + 0xcc) = ch_StartMovement(
				*(int*) (eventBase + 0xc8),
				*(int*) (destination_building + 1),
				-1,
				0,
				1,
				(int) str_Pruegel
			);
			*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
			return;
		}
		goto resolve_brawl;
	case 2:
		*(int*) (eventBase + 0xcc) = -1;
		hired_fighter = gm_LookupEntityRecordById(*(int*) (eventBase + 0xc8));
		if (hired_fighter == 0) {
			*(int*) (eventBase + 0x70) = -1;
			return;
		}
		if (*(int*) (*(int*) (hired_fighter + 0x184) + 0x128) != 0) {
			actionTime = (char*) (eventBase + 0x52);
			*(pos14_7f4c00*) actionTime = *&gm_GameTime;
			gm_AddTime((int*) actionTime, 0, 4, 0);
			*(int*) (eventBase + 0x70) = 2;
			return;
		}
		*(int*) (eventBase + 0x70) = 7;
		return;
	case 7:
		destination_building = gm_StartFilteredEntitySearch(1, 1, *(int*) (eventBase + 0xd0));
		target_entity = gm_LookupEntityRecordById(*(int*) (eventBase + 0xb4));
		if (destination_building != 0 && target_entity != 0) {
			patrolSearch[0] = destination_building;
			patrolSearch[1] = 0x457a0000;
			patrolSearch[2] = eventBase;
			patrolSearch[3] = 0;
			if (he_DetectNearbyPatrolAction(patrolSearch) != 0) {
				*(int*) (eventBase + 0xcc) = gm_TryRecordCrime(
					0x15,
					1,
					*(int*) (*(unsigned short*) (eventBase + 8) * 0x21c + (unsigned long) &gm_EntityIdField),
					*(int*) (target_entity + 4),
					*(int*) (destination_building + 1)
				);
				*(int*) (eventCursor + 0xd4) = *(int*) (patrolSearch[3] + 4);
				*(int*) (eventCursor + 0x70) = 8;
				eventCursor += 0x52;
				*(pos14_7f4c00*) eventCursor = *&gm_GameTime;
				return;
			}
		}
	resolve_brawl:
		*(int*) (eventBase + 0x70) = 4;
		return;
	case 8:
		pending_command_id = *(int*) (eventBase + 0xcc);
		if (pending_command_id != -1 && cm_GetCommandStatus(pending_command_id) == 0) {
			return;
		}
		target_building = gm_StartFilteredEntitySearch(1, 1, *(int*) (eventBase + 0xac));
		patrol_action = he_StartHandlungSearch(1, 1, *(int*) (eventBase + 0xd4));
		if (target_building != 0 && patrol_action != 0 && *(int*) (patrol_action + 0xd4) == *(int*) (eventBase + 4) &&
			*(int*) (eventBase + 0xcc) != -1) {
			patrol_entity = gm_LookupEntityRecordById(*(int*) (eventBase + 0xd4));
			command_result = cm_GetCommandResult(*(int*) (eventBase + 0xcc));
			if (command_result != 0 && patrol_entity != 0) {
				cm_RequestLinkEvidence(*(int*) command_result, *(int*) (patrol_entity + 4));
			}
			*(int*) (eventBase + 0x70) = 9;
			gm_AddTime((int*) (eventBase + 0x52), 0, 10, 0);
			return;
		}
		*(int*) (eventBase + 0x70) = -1;
		return;
	case 9:
		patrol_action = he_StartHandlungSearch(1, 1, *(int*) (eventBase + 0xd4));
		if (patrol_action == 0) {
			*(int*) (eventBase + 0x70) = -1;
			return;
		}
		if (*(int*) (patrol_action + 0xd4) == *(int*) (eventBase + 4)) {
			gm_AddTime((int*) (eventBase + 0x52), 0, 6, 0);
			return;
		}
		ch_StartMovement(*(int*) (eventBase + 0xc8), *(int*) (eventBase + 0x10), -1, 0, 1, (int) str_Pruegel);
		*(pos14_7f4c00*) (eventBase + 0x52) = *&gm_GameTime;
		gm_AddTime((int*) (eventBase + 0x52), 0, 4, 0);
		*(int*) (eventBase + 0x70) = 5;
		return;
	case 3:
		ch_StartMovement(*(int*) (eventBase + 0xc8), *(int*) (eventBase + 0x10), -1, 0, 1, (int) str_Pruegel);
		*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
		return;
	case 4:
		if (0 <= gm_CompareGameTime((int) (eventBase + 0x52), (int) &gm_GameTime)) {
			return;
		}
		actionHouseEntity =
			(ENTITY_SLOT*) (*(unsigned short*) (eventBase + 8) * 0x21c + (unsigned long) &gm_EntitySlotTable);
		target_entity = gm_LookupEntityRecordById(*(int*) (eventBase + 0xb4));
		if (target_entity == 0) {
			*(int*) (eventBase + 0x70) = -1;
			return;
		}
		privilege_result = gm_EvalSkill3PrivilegeCheck((int) actionHouseEntity, target_entity, (int) privilegeLevel);
		if (gm_HasActiveSpecialObject(target_entity, 0x2c0)) {
			gm_ModifyHealth(actionHouseEntity->entity_id.s32, -1);
			if (actionHouseEntity->entity_state.c == 6 || actionHouseEntity->entity_state.c == 7) {
				io_FormatTextBuffer(buf, 0x1012, *(unsigned short*) target_entity, 2);
				he_PostEntityMessage(actionHouseEntity->entity_id.s32, -1, buf, 0, 0x5fa, 0);
			}
			if (*(char*) (target_entity + 2) == 6 || *(char*) (target_entity + 2) == 7) {
				io_FormatTextBuffer(buf, 0x1010);
				he_PostEntityMessage(*(int*) (target_entity + 4), -1, buf, 0, 0x5fb, str_NACHRICHTEN_HS_17);
			}
			*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
			return;
		}
		else if (gm_HasActiveSpecialObject(target_entity, 0x17c) != 0) {
			if (actionHouseEntity->entity_state.c == 6 || actionHouseEntity->entity_state.c == 7) {
				io_FormatTextBuffer(buf, 0xff3);
				he_PostEntityMessage(actionHouseEntity->entity_id.s32, -1, buf, 0, 0x5fa, 0);
			}
			*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
			return;
		}
		else {
			targetType = *(char*) (target_entity + 2);
			if (privilege_result != 0) {
				if (targetType == 6 || targetType == 7) {
					io_FormatTextBuffer(buf, 0x173b, 2);
					he_PostEntityMessage(*(int*) (target_entity + 4), -1, buf, 0, 0x5fb, str_NACHRICHTEN_HS_17);
				}
				if (actionHouseEntity->entity_state.c == 6 || actionHouseEntity->entity_state.c == 7) {
					io_FormatTextBuffer(buf, 0x173a, *(unsigned short*) target_entity);
					he_PostEntityMessage(actionHouseEntity->entity_id.s32, -1, buf, 0, 0x5fa, 0);
				}
				if (gm_HasActiveSpecialObject(target_entity, 0x2b4)) {
					gm_ModifyHealth(*(int*) (eventBase + 0xb4), -1);
				}
				else {
					gm_ModifyHealth(*(int*) (eventBase + 0xb4), -2);
				}
			}
			else {
				if (targetType == 6 || targetType == 7) {
					io_FormatTextBuffer(buf, 0x173d);
					he_PostEntityMessage(*(int*) (target_entity + 4), -1, buf, 0, 0x5fb, 0);
				}
				if (actionHouseEntity->entity_state.c == 6 || actionHouseEntity->entity_state.c == 7) {
					io_FormatTextBuffer(buf, 0x173c, *(unsigned short*) target_entity);
					he_PostEntityMessage(actionHouseEntity->entity_id.s32, -1, buf, 0, 0x5fa, 0);
				}
			}
			gm_TryRecordCrime(
				0x15,
				1,
				*(int*) (*(unsigned short*) (eventBase + 8) * 0x21c + (unsigned long) &gm_EntityIdField),
				*(int*) (eventBase + 0xb4),
				*(int*) (eventBase + 0xac)
			);
			targetType = *(char*) (target_entity + 2);
			if (targetType != 6 && targetType != 7) {
				cm_RequestCopyEntityData(actionHouseEntity->entity_id.s32, *(int*) (target_entity + 4), -0x19, 1);
			}
		}
		*(int*) (eventBase + 0x70) = *(int*) (eventBase + 0x70) + 1;
		return;
	case 5: /* refresh */
		hired_fighter = gm_LookupEntityRecordById(*(int*) (eventBase + 0xc8));
		if (hired_fighter == 0) {
			*(int*) (eventBase + 0x70) = -1;
			return;
		}
		if (*(int*) (*(int*) (hired_fighter + 0x184) + 0x128) != 0) {
			*(pos14_7f4c00*) (eventBase + 0x52) = *&gm_GameTime;
			gm_AddTime((int*) (eventBase + 0x52), 0, 4, 0);
			return;
		}
		*(int*) (eventBase + 0x70) = -1;
		return;
	case -2:
	case -1:
		if (*(int*) (eventBase + 0xc8) != -1) {
			cm_RequestKillSpieler(*(int*) (eventBase + 0xc8), 1);
		}
		he_FreeAction(eventBase);
		return;
	}
}
