#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern unsigned char g_slot_table[];
unsigned short* sim_StartEntityQueryByType(unsigned char*);
int init_SpawnBuildingCharacter(int, int, int, int, int);

/* Inferred name; native Gold citizen creation controlled by flags. */
/* ADDRESS: GOLD 0x004fddb0 */
/* ADDRESS: GOLDDE 0x004fddb0 */
char* sim_CreateCitizenFromFlags(
	unsigned char flags,
	int citizen_type,
	int initial_age,
	int occupation_code,
	int worker_role_id,
	char* query_entity
)
{
	int new_entity_slot;
	char* citizen_record;
	char* query_result;

	if (flags & 1) {
		new_entity_slot = sim_FindAndMatchParents(initial_age) & 0xffff;
		if (new_entity_slot != 0xffff && (flags & 2)) {
			*(char*) &((ENTITY_RECORD_VIEW*) g_slot_table)[new_entity_slot].active = worker_role_id;
			*(char*) &((ENTITY_RECORD_VIEW*) g_slot_table)[new_entity_slot].stat_category = occupation_code;
		}
	}
	else {
		new_entity_slot = gm_CreateCharacterEntity(
							  citizen_type,
							  -1,
							  -1,
							  initial_age,
							  0,
							  occupation_code & 0xff,
							  worker_role_id & 0xff,
							  2
						  ) &
						  0xffff;
	}
	if (new_entity_slot == 0xffff) {
		return 0;
	}
	citizen_record = ((char*) &((ENTITY_RECORD_VIEW*) g_slot_table)[new_entity_slot]);
	if (!(flags & 4)) {
		return citizen_record;
	}
	{
		if (query_entity != 0) {
			query_result = (char*) sim_StartEntityQueryByType((unsigned char*) query_entity);
			if (query_result != 0) {
				init_SpawnBuildingCharacter(
					((ENTITY_SLOT*) citizen_record)->entity_id.s32,
					*(int*) (query_entity + 1),
					*(int*) (query_result + 2),
					0,
					0
				);
			}
		}
	}
	return citizen_record;
}
