#include "Develop/DieGildeAddOn/command/cm_employ_worker_cmd.h"

/* SIZE 0x10 */
typedef struct CM_WORKPLACE_COORDS {
	int data[4];
} CM_WORKPLACE_COORDS;

#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/nt_connection.h"
#include "Develop/game_common.h"

#include <stdlib.h>
char* sim_StartEntityQueryByType(uchar*);
char* gm_FindBuildingPrimarySlot(ushort*);
char* init_SpawnBuildingCharacter(int, int, int, int, int);
int* gm_GetEquippedCombatGear(char*);
int sim_PriorityUpdate(char*, char*);
int ahm_ResetEntityState(char*);

/* ADDRESS: GOLDTL 0x004cbde0 */
/* ADDRESS: GOLDDETL 0x004b95c0 */
/* ADDRESS: GOLDDE 0x004cb250 */
int cm_ClientExEmployWorker(CM_EMPLOY_WORKER_CMD* cmd, char* result)
{
	ushort* building_entity;
	ENTITY_SLOT* citizen_entity;
	int* building_type_ptr;
	ushort* workplace_entity;
	char* q;
	char worker_role_id;

	workplace_entity = (ushort*) 0;
	if (nt_ClientSocket != -1) {
		gm_NextEntityId = cmd->new_entity_id;
	}
	else {
		cmd->random_seed = rand();
	}
	srv_SeedRandom(cmd->random_seed);
	building_entity = gm_StartFilteredEntitySearch(1, 1, cmd->player_id);
	if (building_entity == (ushort*) 0) {
		return 1;
	}
	citizen_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(cmd->worker_id);
	if (cmd->residence_id != -1) {
		workplace_entity = gm_StartFilteredEntitySearch(1, 1, cmd->residence_id);
		if (workplace_entity == (ushort*) 0) {
			return 1;
		}
	}
	else {
		if (citizen_entity != 0) {
			workplace_entity = (ushort*) citizen_entity->current_building.p;
		}
	}

	if (citizen_entity == 0 || citizen_entity->home_building.s32 != 0) {
		citizen_entity = (ENTITY_SLOT*) sim_CreateCitizen(
			'\x06',
			(uint) cmd->assignment_flag.u8,
			0x12,
			(uchar) cmd->worker_kind,
			(uchar) cmd->role_id,
			workplace_entity
		);
	}

	if (citizen_entity == 0) {
		if (result != (char*) 0) {
			*result = '\x02';
			result[1] = '\x01';
			*(char**) (result + 6) = (char*) citizen_entity;
		}
		return 2;
	}
	if (cmd->role_id != '\0') {
		citizen_entity->role_id.c = cmd->role_id;
	}
	if (cmd->worker_kind != '\0') {
		citizen_entity->occupation_code.c = cmd->worker_kind;
	}
	else {
		citizen_entity->occupation_code.c = '\0';
	}
	citizen_entity->entity_state.c = cmd->assignment_flag.c;
	if (citizen_entity->character_instance.p == 0) {
		if (workplace_entity != (ushort*) 0) {
			q = sim_StartEntityQueryByType((uchar*) workplace_entity);
			if (q != 0 && *(int*) (q + 2) != -1) {
				init_SpawnBuildingCharacter(
					citizen_entity->entity_id.s32,
					*(int*) ((char*) workplace_entity + 1),
					*(int*) (q + 2),
					0,
					0
				);
			}
		}
		else {
			q = gm_FindBuildingPrimarySlot(building_entity);
			if (q != 0 && *(int*) (q + 2) != -1) {
				init_SpawnBuildingCharacter(
					citizen_entity->entity_id.s32,
					*(int*) ((char*) building_entity + 1),
					*(int*) (q + 2),
					0,
					0
				);
			}
		}
	}
	worker_role_id = cmd->role_id;
	if (worker_role_id == '\x02' || worker_role_id == '\x01' || worker_role_id == '\x10' || worker_role_id == '\x0f' ||
		worker_role_id == '\x14' || worker_role_id == '\x13') {
		building_type_ptr = gm_GetEquippedCombatGear((char*) citizen_entity);
		if (*building_type_ptr == 0) {
			gm_AllocObjekt(citizen_entity->entity_id.s32, 0x154, 1);
			ch_UpdateHeldObjectAttachment((char*) citizen_entity);
		}
	}
	else {
		building_type_ptr = gm_GetEquippedCombatGear((char*) citizen_entity);
		if (*building_type_ptr != 0) {
			gm_SubObjekt(citizen_entity->entity_id.s32, (uint) *building_type_ptr, 1);
			ch_UpdateHeldObjectAttachment((char*) citizen_entity);
		}
	}
	citizen_entity->home_building.u16p = building_entity;
	if (workplace_entity != (ushort*) 0) {
		sim_PriorityUpdate((char*) citizen_entity, (char*) workplace_entity);
	}
	*(int*) ((char*) citizen_entity + 0x174) = 0;
	citizen_entity->f_1c8.u32 = citizen_entity->f_1c8.u32 & 0xffffdfff;
	ahm_ResetEntityState((char*) citizen_entity);
	*(CM_WORKPLACE_COORDS*) ((char*) citizen_entity + 0x1b4) = *(CM_WORKPLACE_COORDS*) ((int) building_entity + 0x99);
	if (cmd->worker_kind != '\0') {
		citizen_entity->ai_spending_budget = *(int*) ((int) building_entity + 0x39);
	}
	if (result != (char*) 0) {
		*result = '\x01';
		result[1] = '\x01';
		*(char**) (result + 6) = (char*) citizen_entity;
	}
	return 0;
}
