#include "Develop/DieGildeAddOn/game/entity_record.h"

typedef struct Rec18 {
	char pad0[8];
	unsigned char x8;
	char pad9[0xf];
} Rec18;
/* SIZE 0x18 */

int amt_GetRoleTemplate(int idx, Rec18* out);
#include "Develop/DieGildeAddOn/game/aemter.h"
int amt_CollectOfficeCandidates(int k, int max, ENTITY_RECORD** out);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int ai_SelectRankedCandidates(ENTITY_RECORD* e, int a, int* b, int c, float r, int* out);

/* ADDRESS: GOLDTL 0x0049fc80 */
/* ADDRESS: GOLDDETL 0x0048e6b0 */
/* ADDRESS: GOLDDE 0x004a0240 */
ENTITY_RECORD* ai_PickOfficeRival(ENTITY_RECORD* subject)
{
	ENTITY_RECORD* list[5];
	Rec18 roleTmpl;
	Rec18 rivalTmpl;
	ENTITY_RECORD* best;
	ENTITY_RECORD* candidate;
	float favor;
	int i;

	best = 0;
	if (subject->role_flags[1] == 0) {
		float bestFavor;

		amt_GetRoleTemplate(subject->role_flags[2], &roleTmpl);
		for (i = 0; i < 768; i++) {
			candidate = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
			if (candidate->role_flags[1] != 0 &&
				srv_GetEntityOfficeSlot((unsigned char*) candidate, &roleTmpl, &rivalTmpl) != 0 && roleTmpl.x8 <= 1) {
				if (best == 0) {
					best = candidate;
					bestFavor = gm_CalcEntityFavor(subject->entity_index, candidate->entity_index, 1);
				}
				else {
					favor = gm_CalcEntityFavor(subject->entity_index, candidate->entity_index, 1);
					if (favor < bestFavor) {
						bestFavor = favor;
						best = candidate;
					}
				}
			}
		}
	}
	else {
		if (subject->role_flags[3] != 0) {
			int candidateCount;
			float bestFavor;

			candidateCount = amt_CollectOfficeCandidates(subject->role_flags[3], 5, list);
			if (candidateCount != 0) {
				for (i = 0; i < candidateCount; i++) {
					if (list[i] != subject) {
						if (best == 0) {
							best = list[i];
							bestFavor = gm_CalcEntityFavor(subject->entity_index, best->entity_index, 1);
						}
						else {
							favor = gm_CalcEntityFavor(subject->entity_index, list[i]->entity_index, 1);
							if (favor < bestFavor) {
								best = list[i];
								bestFavor = favor;
							}
						}
					}
				}
				if (best != 0) {
					if (candidateCount * 8.0f + 52.0f < bestFavor) {
						best = 0;
					}
				}
			}
		}
		if (best == 0) {
			int mask;
			int idx;

			mask = 0xc00;
			if (ai_SelectRankedCandidates(subject, 1, &mask, 0, 25.0f, &idx) != 0) {
				return ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[(unsigned short) idx]);
			}
		}
	}
	return best;
}
