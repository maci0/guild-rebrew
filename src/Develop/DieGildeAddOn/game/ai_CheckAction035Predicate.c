#include <string.h>

unsigned short gm_RandomMod(int n);
#include "Develop/DieGildeAddOn/game/aemter.h"
char* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);

/* ADDRESS: GOLDDETL 0x00497b60 */
/* ADDRESS: GOLDDE 0x004a9700 */
int ai_CheckAction035Predicate(char* unused, char* entity, char* ctx, char* unused2, char* out)
{
	int id;
	float favor_score;
	char* candidate_entities[6];
	OFFICE_SLOT office_slots[6];
	int office_slot_count;
	int office_slot_index;
	int candidate_index;
	int remaining_candidates;
	char* candidate_entity;

	if (*(int*) (entity + 0x1c8) & 0x100) {
		return 0x20;
	}
	if (*(int*) (entity + 0x194) < 4) {
		return 0x20;
	}
	if (*(int*) ctx == 1) {
		id = *(int*) (entity + 4);
	}
	else if (*(int*) ctx == 2 && *(char**) (ctx + 0x21c) != 0) {
		id = *(int*) (*(char**) (ctx + 0x21c) + 4);
	}
	else {
		return 0;
	}
	office_slot_count = amt_FindOfficeSlotsByKind(4, 6, office_slots);
	for (office_slot_index = 0; office_slot_index < office_slot_count; office_slot_index++) {
		candidate_entities[office_slot_index] = gm_LookupEntityRecordById(office_slots[office_slot_index].mplayerid);
	}
	for (office_slot_index = office_slot_count; office_slot_index < 6; office_slot_index++) {
		candidate_entities[office_slot_index] = 0;
	}
	candidate_index = gm_RandomMod(6);
	for (remaining_candidates = 6; remaining_candidates != 0;) {
		candidate_entity = candidate_entities[candidate_index];
		if (candidate_entity != 0 && id != *(int*) (candidate_entity + 4)) {
			favor_score = gm_CalcEntityFavor(*(unsigned short*) candidate_entity, *(unsigned short*) entity, 1);
			if (gm_RandomMod(0x10) + 16.0f > favor_score) {
				candidate_entity = candidate_entities[candidate_index];
				if (candidate_entity == 0 || *(int*) (entity + 0x5c) == *(int*) (candidate_entity + 4)) {
					return 0;
				}
				out[0] = 7;
				*(int*) (out + 4) = *(int*) (candidate_entity + 4);
				return 1;
			}
		}
		remaining_candidates--;
		candidate_index = (candidate_index + 1) % 6;
	}
	return 0;
}
