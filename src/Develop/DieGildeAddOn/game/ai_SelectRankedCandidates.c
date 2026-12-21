#include "Develop/DieGildeAddOn/game/entity_candidate.h"

#include <string.h>

typedef struct Query {
	int x0;
	int flags;
	char pad8[0x14 - 8];
	int kind;
	char pad18[0x1c - 0x18];
	unsigned short name[0x10];
	char pad3c[0x40 - 0x3c];
	int x40;
	char pad44[0x50 - 0x44];
} Query;
/* SIZE 0x50 */

extern char* ai_FeudTargetEntity;
extern unsigned int gm_EntityCandidateCount;

int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
ENTITY_CANDIDATE* gm_StepEntityCandidateRing(void);

/* ADDRESS: GOLD 0x004a58d0 */
/* ADDRESS: GOLDTL 0x004a5340 */
/* ADDRESS: GOLDDETL 0x00493d40 */
/* ADDRESS: GOLDDE 0x004a58d0 */
int ai_SelectRankedCandidates(
	unsigned short* actor,
	unsigned int requested_count,
	unsigned int* filter_flags,
	float minimum_score,
	float maximum_score,
	unsigned short* candidate_slots
)
{
	Query query;
	int selected_count;
	int found;
	int candidates_remaining;
	int exclusion_index;
	ENTITY_CANDIDATE* candidate;

	if (requested_count > 3) {
		return 0;
	}
	memset(&query, 0, sizeof(query));
	for (exclusion_index = 0; exclusion_index < 0x10; exclusion_index++) {
		query.name[exclusion_index] = 0xffff;
	}
	selected_count = 0;
	query.kind = 2;
	if (ai_FeudTargetEntity != 0 && !(query.flags & 0x10000000)) {
		query.x40 = 0;
		query.flags = *filter_flags;
		if (gm_MatchesTargetFilter(*actor, *((unsigned short*) ai_FeudTargetEntity), (unsigned char*) &query, 0) != 0) {
			*candidate_slots = *((unsigned short*) ai_FeudTargetEntity);
			selected_count = 1;
		}
	}
	for (; selected_count < requested_count; selected_count++) {
		query.flags = filter_flags[selected_count];
		if (selected_count != 0) {
			query.name[selected_count] = candidate_slots[selected_count - 1];
		}
		else {
			query.name[0] = *actor;
		}
		found = 0;
		candidates_remaining = *(int*) &gm_EntityCandidateCount;
		candidate = gm_StepEntityCandidateRing();
		while (candidates_remaining != 0) {
			if (candidate->entity == 0) {
				return 0;
			}
			if (!(candidate->score < minimum_score) && !(candidate->score > maximum_score) &&
				gm_MatchesTargetFilter(*actor, *(unsigned short*) candidate->entity, (unsigned char*) &query, 0) != 0) {
				candidate_slots[selected_count] = *(unsigned short*) candidate->entity;
				found = 1;
			}
			candidates_remaining--;
			candidate = gm_StepEntityCandidateRing();
			if (!found) {
				continue;
			}
			break;
		}
		if (!found) {
			return 0;
		}
	}
	return 1;
}
