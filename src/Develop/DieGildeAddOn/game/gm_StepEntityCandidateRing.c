#include "Develop/DieGildeAddOn/game/entity_candidate.h"

extern unsigned int gm_EntityCandidateCount;


/* ADDRESS: GOLDTL 0x004a34d0 */
/* ADDRESS: GOLDDE 0x00491f00 */
ENTITY_CANDIDATE* __cdecl gm_StepEntityCandidateRing(void)
{
	unsigned int n;
	ENTITY_CANDIDATE_RING* r;
	ENTITY_CANDIDATE* cur;

	n = gm_EntityCandidateCount;
	r = g_664448;
	cur = r->cur;
	if (n == 0)
		return g_10082a0;
	r->cur = &g_10082a0[(cur - g_10082a0 + r->step) % n];
	return cur;
}
