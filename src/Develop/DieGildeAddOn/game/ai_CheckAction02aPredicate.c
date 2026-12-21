#include "entity_record.h"

extern float flt_77_0;
extern float flt_60_0_ai;

unsigned short gm_RandomMod(int n);
int ai_SelectRankedCandidates(char* e, int a, int* b, float c, float r, unsigned short* out);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);

/* ADDRESS: GOLDDETL 0x00497380 */
/* ADDRESS: GOLDDE 0x004a8f20 */
int ai_CheckAction02aPredicate(char* unused1, char* e, char* ctx, char* unused2, char* out)
{
	unsigned short idx[2];
	int mask[2];
	float d1;
	float d2;

	mask[0] = 0xf00500;
	mask[1] = 0xf00500;
	if (ai_SelectRankedCandidates(e, 2, mask, 33.0f, gm_RandomMod(0x18) + flt_77_0, idx) == 0) {
		return 0;
	}
	d1 = gm_CalcEntityFavor(idx[0], idx[1], 1);
	d2 = gm_CalcEntityFavor(idx[1], idx[0], 1);
	if (!(d1 > flt_60_0_ai) || !(d2 > flt_60_0_ai)) {
		out[0] = 7;
		*(int*) (out + 4) = ((ENTITY_RECORD*) gm_EntitySlotTable)[idx[0]].entity_id;
		*(int*) (out + 8) = ((ENTITY_RECORD*) gm_EntitySlotTable)[idx[1]].entity_id;
		return 1;
	}
	return 0;
}
