#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "entity_record.h"

unsigned short gm_RandomMod(int n);
int ai_SelectRankedCandidates(char* e, int n, int* lim, float minimum_score, float r, unsigned short* ids);
int he_HasNoActiveEvent04b(char* e, ENTITY_RECORD* t);

/* ADDRESS: GOLDTL 0x004a9540 */
/* ADDRESS: GOLDDETL 0x00497880 */
/* ADDRESS: GOLDDE 0x004a9420 */
int ai_PreparePrivFurchtEinfloessen(int unused1, char* actor, int unused3, int unused4, char* out)
{
	int filterMask;
	unsigned short targetId;

	if (*(int*) (actor + 0x194) < 2) {
		return 0;
	}
	filterMask = 0xf00500;
	if (!ai_SelectRankedCandidates(actor, 1, &filterMask, 0.0f, (float) gm_RandomMod(0x20) + 40.0f, &targetId)) {
		return 0;
	}
	if (!he_HasNoActiveEvent04b(actor, ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[targetId]))) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[targetId].entity_id;
	return 1;
}
