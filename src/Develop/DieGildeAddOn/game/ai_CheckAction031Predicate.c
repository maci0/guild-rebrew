#include "entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"








unsigned short __cdecl gm_RandomMod(int n);
int __cdecl ai_SelectRankedCandidates(char* e, int n, int* lim, float a4, float r, unsigned short* ids);

/* ADDRESS: GOLD 0x004a95d0 */
/* ADDRESS: GOLDTL 0x004a96f0 */
/* ADDRESS: GOLDDE 0x00497a30 */
int __cdecl ai_CheckAction031Predicate(int unused1, char* e, int unused3, int unused4, char* out)
{
	int lim;
	unsigned short id;

	if (*(int*) (e + 0x1cc) & 0x80000) {
		return 0;
	}
	lim = 0xf00d00;
	if (!ai_SelectRankedCandidates(e, 1, &lim, 20.0f, (float) gm_RandomMod(0x20) + 32.0f, &id)) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) = ((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[id].entity_id;
	return 1;
}
