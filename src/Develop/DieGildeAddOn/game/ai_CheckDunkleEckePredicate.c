#include "entity_record.h"

unsigned short gm_RandomMod(int n);
int ai_SelectRankedCandidates(char* e, int n, int* lim, float minimum_score, float r, unsigned short* ids);

/* ADDRESS: GOLDTL 0x004a9780 */
/* ADDRESS: GOLDDETL 0x00497ac0 */
/* ADDRESS: GOLDDE 0x004a9660 */
int ai_CheckDunkleEckePredicate(int unused1, char* entity, int unused3, int unused4, char* out)
{
	int searchFilter;
	unsigned short id;

	if (*(int*) (entity + 0x1cc) & 0x40000) {
		return 0;
	}
	if (*(int*) (entity + 0x194) < 8) {
		return 0;
	}
	searchFilter = 0xf00d00;
	if (!ai_SelectRankedCandidates(entity, 1, &searchFilter, 0.0f, (float) gm_RandomMod(0x10) + 18.0f, &id)) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) = (&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id])->entity_id;
	return 1;
}
