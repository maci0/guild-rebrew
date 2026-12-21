/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_candidate.h"
/* clang-format on */

extern unsigned int gm_EntityCandidateCount;

/* ADDRESS: GOLDTL 0x004a34d0 */
/* ADDRESS: GOLDDETL 0x00491f00 */
/* ADDRESS: GOLDDE 0x004a3a90 */
ENTITY_CANDIDATE* gm_StepEntityCandidateRing(void)
{
	unsigned int n;
	ENTITY_CANDIDATE_RING* r;
	ENTITY_CANDIDATE* cur;

	n = gm_EntityCandidateCount;
	r = ai_CandidateRingPtr;
	cur = r->cur;
	if (n == 0) {
		return ai_ActionCandidates;
	}
	r->cur = &ai_ActionCandidates[(cur - ai_ActionCandidates + r->step) % n];
	return cur;
}
