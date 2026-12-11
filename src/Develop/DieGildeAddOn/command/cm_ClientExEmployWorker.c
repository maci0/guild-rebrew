#include "Develop/DieGildeAddOn/command/cm_employ_worker_cmd.h"
typedef unsigned short ushort;
typedef unsigned char uchar;
typedef unsigned int uint;

/* SIZE 0x10 */
typedef struct CM_WORKPLACE_COORDS {
	int data[4];
} CM_WORKPLACE_COORDS;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include <stdlib.h>
void srv_SeedRandom(int);
unsigned short* gm_StartFilteredEntitySearch(int, ...);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
char* sim_CreateCitizen(char, unsigned int, int, unsigned char, unsigned char, unsigned short*);
char* sim_StartEntityQueryByType(uchar*);
char* gm_FindBuildingPrimarySlot(ushort*);
char* init_SpawnBuildingCharacter(int, int, int, int, int);
int* ahm_QueryEntityBuildingType(char*);
void gm_SubObjekt(int, uint, int);
int sim_PriorityUpdate(char*, char*);
int ahm_ResetEntityState(char*);


/* ADDRESS: GOLDTL 0x004cbde0 */
/* ADDRESS: GOLDDE 0x004b95c0 */
int cm_ClientExEmployWorker(CM_EMPLOY_WORKER_CMD* cmd, char* result)
{
	ushort* building_entity;
	ENTITY_SLOT* citizen_entity;
	int* building_type_ptr;
	ushort* workplace_entity;
	char* q;
	char worker_type;

	workplace_entity = (ushort*) 0;
	if (nt_ClientSocket != -1)
		gm_NextEntityId = cmd->f_1f;
	else
		cmd->f_23 = rand();
	srv_SeedRandom(cmd->f_23);
	building_entity = gm_StartFilteredEntitySearch(1, 1, cmd->f_10);
	if (building_entity == (ushort*) 0)
		return 1;
	citizen_entity = gm_LookupEntityRecordById(cmd->f_19);
	if (cmd->f_14 != -1) {
		workplace_entity = gm_StartFilteredEntitySearch(1, 1, cmd->f_14);
		if (workplace_entity == (ushort*) 0)
			return 1;
	}
	else {
		if (citizen_entity != 0) {
			workplace_entity = (ushort*) citizen_entity->current_building.p;
		}
	}

	if (citizen_entity == 0 || citizen_entity->home_building.s32 != 0) {
		citizen_entity = (ENTITY_SLOT*) sim_CreateCitizen(
			'\x06',
			(uint) cmd->f_18.u8,
			0x12,
			(uchar) cmd->f_1e,
			(uchar) cmd->f_1d,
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
	if (cmd->f_1d != '\0') {
		citizen_entity->active.c = cmd->f_1d;
	}
	if (cmd->f_1e != '\0') {
		citizen_entity->age.c = cmd->f_1e;
	}
	else {
		citizen_entity->age.c = '\0';
	}
	citizen_entity->entity_state.c = cmd->f_18.c;
	if (citizen_entity->f_184.p == 0) {
		if (workplace_entity != (ushort*) 0) {
			q = sim_StartEntityQueryByType((uchar*) workplace_entity);
			if (q != 0 && *(int*) (q + 2) != -1)
				init_SpawnBuildingCharacter(citizen_entity->entity_id.s32, *(int*) ((char*) workplace_entity + 1), *(int*) (q + 2), 0, 0);
		}
		else {
			q = gm_FindBuildingPrimarySlot(building_entity);
			if (q != 0 && *(int*) (q + 2) != -1)
				init_SpawnBuildingCharacter(citizen_entity->entity_id.s32, *(int*) ((char*) building_entity + 1), *(int*) (q + 2), 0, 0);
		}
	}
	worker_type = cmd->f_1d;
	if (worker_type == '\x02' || worker_type == '\x01' || worker_type == '\x10' ||
		worker_type == '\x0f' || worker_type == '\x14' || worker_type == '\x13') {
		building_type_ptr = ahm_QueryEntityBuildingType((char*) citizen_entity);
		if (*building_type_ptr == 0) {
			gm_AllocObjekt(citizen_entity->entity_id.s32, 0x154, 1);
			ch_UpdateHeldObjectAttachment((char*) citizen_entity);
		}
	}
	else {
		building_type_ptr = ahm_QueryEntityBuildingType((char*) citizen_entity);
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
	if (cmd->f_1e != '\0') {
		citizen_entity->f_1b8 = *(int*) ((int) building_entity + 0x39);
	}
	if (result != (char*) 0) {
		*result = '\x01';
		result[1] = '\x01';
		*(char**) (result + 6) = (char*) citizen_entity;
	}
	return 0;
}
