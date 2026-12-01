


#include "Develop/DieGildeAddOn/game/entity_record.h"

unsigned int __cdecl gm_FindSimilarEntities(unsigned short* e, unsigned int max, int a2, float lo, float hi, unsigned short* out);

/* ADDRESS: GOLDDE 0x005b4140 */
void __cdecl gm_FindWerbungCandidates(char* e, int* count, int* out)
{
	unsigned short ids[10];
	int i;
	int type;

	type = (e[9] != 0 ? -1 : 0) + 0xc0540a;
	*count = gm_FindSimilarEntities(e, 9, type, 0, 100.0f, ids);
	for (i = 0; i < *count; i++) {
		out[i] = *(int*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[ids[i]].entity_id;
	}
}
