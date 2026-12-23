extern char gm_ActiveTownIndex[];
static const float flt_0_01 = 0.01f;
static const float flt_0_015 = 0.015f;
static const float flt_0_02 = 0.02f;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

/* SIZE 0x21c */

unsigned short gm_RandomMod(int n);
int ai_SelectRankedCandidates(char* e, int a, int* b, int c, float r, int* out);
int amt_GetRoleLevel(int k);
int gm_SumQueryEntryValues(int a, char b);
int gm_CalcPersonWealth(unsigned short raw_idx);

/* ADDRESS: GOLD 0x0048e820 */
/* ADDRESS: GOLDTL 0x0048ddd0 */
/* ADDRESS: GOLDDETL 0x0047cca0 */
/* ADDRESS: GOLDDE 0x0048e830 */
int ai_SetupSecretRoomMode2(char* actor, char* thresholdOut, char* resultOut)
{
	int mask;
	ENTITY_RECORD* target;
	int n;
	int nv;
	int tot[3];
	int thr[3];
	int total;

	mask = 0xf00500;
	{
		int idx;
		if (ai_SelectRankedCandidates(actor, 1, &mask, 0, gm_RandomMod(0x20) + 32.0f, &idx) == 0) {
			return 0;
		}
		target = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[(unsigned short) idx]);
	}
	n = amt_GetRoleLevel(target->role_flags[1]) / 3 + 2;
	thr[0] = (float) n;
	thr[1] = ((float) n * 1.5f);
	thr[2] = ((float) n * 2);
	if (*(int*) (actor + 0x194) >= thr[2]) {
		n = 2;
	}
	else if (*(int*) (actor + 0x194) >= thr[1]) {
		n = 1;
	}
	else if (*(int*) (actor + 0x194) >= thr[0]) {
		n = 0;
	}
	else {
		return 0;
	}
	gm_SumQueryEntryValues(*(int*) (actor + 0x178), *(char*) &gm_ActiveTownIndex);
	total = gm_CalcPersonWealth(*(unsigned short*) actor);
	total += gm_CalcPersonWealth(target->entity_index);
	tot[0] = ((float) total * *&flt_0_01);
	tot[1] = ((float) total * *&flt_0_015);
	tot[2] = ((float) total * *&flt_0_02);
	if (total >= thr[2]) {
		nv = 2;
	}
	else if (total >= thr[1]) {
		nv = 1;
	}
	else if (total >= thr[0]) {
		nv = 0;
	}
	else {
		return 0;
	}
	if (nv >= n) {
		nv = n;
	}
	*(int*) (resultOut + 8) = tot[nv];
	*(int*) (thresholdOut + 8) = thr[nv];
	*(int*) (resultOut + 0xc) = target->entity_id;
	*(int*) (resultOut + 0x10) = nv;
	*(int*) (thresholdOut + 0x10) = 2;
	return 1;
}
