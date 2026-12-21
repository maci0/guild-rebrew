#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void gm_ModifyHealth(int, int);
void cm_RequestChangeBits(int, int, int, int, int);
int __ftol(void);
void cm_RequestCopyEntityData(int, int, int, int);
void he_ShowZigeunerGroupMessage(void*, int, int*);

/* ADDRESS: GOLDTL 0x004ab7d0 */
/* ADDRESS: GOLDDETL 0x00499b10 */
/* ADDRESS: GOLDDE 0x004ab6b0 */
int ai_RunBlutrache(int actor_address, char* primary_request, char* additional_participants_request)
{
	int health_cost;
	ENTITY_SLOT* target_entity;
	int revenge_participants[4];
	int participant_count;
	int i;
	int damage;

	health_cost = *(int*) (primary_request + 0x10);
	if (additional_participants_request == 0 || actor_address == 0) {
		return 0;
	}
	target_entity = gm_LookupEntityRecordById(*(int*) (primary_request + 4));
	if (target_entity == 0) {
		return 0;
	}
	revenge_participants[0] = (int) gm_LookupEntityRecordById(*(int*) (primary_request + 0xc));
	if (revenge_participants[0] == 0) {
		return 0;
	}
	participant_count = 1;
	revenge_participants[1] = (int) gm_LookupEntityRecordById(*(int*) (primary_request + 8));
	if (revenge_participants[1] == 0) {
		participant_count = 2;
	}
	revenge_participants[participant_count] =
		(int) gm_LookupEntityRecordById(*(int*) (additional_participants_request + 0xc));
	if (revenge_participants[participant_count] == 0) {
		participant_count++;
	}
	revenge_participants[participant_count] =
		(int) gm_LookupEntityRecordById(*(int*) (additional_participants_request + 8));
	if (revenge_participants[participant_count] == 0) {
		participant_count++;
	}
	gm_ModifyHealth(*(int*) (actor_address + 4), -health_cost);
	cm_RequestChangeBits(*(int*) (actor_address + 4), 0x1cc, 4, 8, 0);
	for (i = 0; i < participant_count; i++) {
		damage =
			0x32 - (int) (gm_CalcSkillDuelScore((char*) actor_address, (char*) revenge_participants[i], 4) * -50.0f);
		cm_RequestCopyEntityData(
			target_entity->entity_index.u16,
			*(unsigned short*) revenge_participants[i],
			-damage,
			1
		);
	}
	he_ShowZigeunerGroupMessage(target_entity, participant_count, revenge_participants);
	return 0x44;
}
