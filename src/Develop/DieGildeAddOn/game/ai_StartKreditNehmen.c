#include "Develop/DieGildeAddOn/game/ai_credit_method_records.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern unsigned char* lpGebaeudeINST;
/* AI step: take out a credit. Picks a target building of the right kind and a
 * lender, rates the lender's credit offers and fills the two action packets
 * with the best one; 0x33 on success. */

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad[0x246];
	unsigned char level;
	char pad248[0x24d - 0x248];
} BuildingRow;

extern int ai_SmallCellSearchSteps[];
extern int gm_GameTimeHour;
extern unsigned char* lpGebaeudePROT;

extern float g_662a94;
extern float flt_0_0;

extern unsigned short gm_RandomMod(int);
extern char* he_StartHandlungSearch(int, int, int, int, int);
extern char* he_fn_Handlung(void);
extern int gm_GenerateLoanOffers(char*, short*, int, int*);
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLDTL 0x0049e900 */
/* ADDRESS: GOLDDE 0x0048d330 */
int ai_StartKreditNehmen(int code, short* target, char* ent, char* out1, char* out2)
{
#if defined(REBREW_GOLDDE)
#define AI_CREDIT_THRESHOLD_1 0x617268
#define AI_CREDIT_THRESHOLD_2 0x617264
#define AI_CREDIT_THRESHOLD_3 0x617260
#define AI_CREDIT_RATE_SCALE 0x615cbc
#else
#define AI_CREDIT_THRESHOLD_1 0x664378
#define AI_CREDIT_THRESHOLD_2 0x664374
#define AI_CREDIT_THRESHOLD_3 0x664370
#define AI_CREDIT_RATE_SCALE 0x662dbc
#endif
	int v[4];
	int rec[9];
	GM_LAW_ENTRY law;
	float score[4];
	int n;
	int i;
	int j;
	int t;
	int best;
	BUILDING_RECORD* e;
	BUILDING_RECORD* e2;
	BuildingRow* row;
	float d;

	v[0] = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
	if (((char*) target)[2] == 3) {
		return 0;
	}
	if (code != 0x33 && code != 0x13 && code != 0x10 && code != 0x11) {
		return 0;
	}
	n = 0;
	if (he_StartHandlungSearch(2, 0, 0x23, 2, *(unsigned short*) ent) != 0) {
		do {
			n++;
		} while (he_fn_Handlung() != 0);
	}
	if (gm_RandomMod(10) <= n) {
		return 0;
	}
	if (code == 0x33) {
		t = (gm_GameTimeHour & 0xffff) - 8;
		if (t <= 0 || t < 10) {
			t = t > 0 ? t : 0;
		}
		else {
			t = 10;
		}
		d = (10 - t) * 0.1f;
		d = d * d;
		v[1] = (*(float*) AI_CREDIT_THRESHOLD_1 * d);
		v[2] = (*(float*) AI_CREDIT_THRESHOLD_2 * d);
		v[3] = (d * *(float*) AI_CREDIT_THRESHOLD_3);
		i = 0x100;
		j = gm_RandomMod(i);
		for (;;) {
			e = (BUILDING_RECORD*) ((char*) lpGebaeudeINST + j * 0xa9);
			if (e->type.c != 0 && e->slot_index.s16 == *target) {
				row = &((BuildingRow*) lpGebaeudePROT)[e->type.u8];
				if (((1 << row->kind) & 0x7d4390) != 0 && e->ai_budget_allowance < v[row->level]) {
					break;
				}
			}
			i--;
			j = (j + v[0]) % 0x100;
			if (i == 0) {
				return 0;
			}
		}
		i = 0x100;
		j = gm_RandomMod(i);
		for (;;) {
			e2 = (BUILDING_RECORD*) ((char*) lpGebaeudeINST + j * 0xa9);
			if (e2->type.c != 0 && e2->slot_index.s16 != *target &&
				((BuildingRow*) lpGebaeudePROT)[e2->type.u8].kind == 5) {
				break;
			}
			i--;
			j = (j + v[0]) % 0x100;
			if (i == 0) {
				return 0;
			}
		}
		n = gm_GenerateLoanOffers((char*) e2, target, 3, rec);
		if (n <= 0) {
			return 0;
		}
		gm_GetLawEntry(0xe, &law);
		for (i = 0; i < n; i++) {
			score[i + 1] = (float) (law.value - 2) / rec[i * 3 + 2] *
						   (rec[i * 3 + 1] * *(float*) AI_CREDIT_RATE_SCALE) * rec[i * 3];
		}
		d = flt_0_0;
		best = -1;
		for (i = 0; i < n; i++) {
			if (d < score[i + 1]) {
				d = score[i + 1];
				best = i;
			}
		}
		/* Preserve the measured native bounds check. */
		/* clang-format off */
		if (best < 0 && best > 2)
			return 0;
		/* clang-format on */
		((AI_CREDIT_ACTION*) out1)->kind = 4;
		((AI_CREDIT_ACTION*) out1)->lender_building_id = e2->entity_id.s32;
		((AI_CREDIT_ACTION*) out1)->loan_target_building_id = e->entity_id.s32;
		((AI_CREDIT_TERMS*) out2)->kind = 0x14;
		((AI_CREDIT_TERMS*) out2)->principal_amount = rec[best * 3];
		((AI_CREDIT_TERMS*) out2)->term_days = rec[best * 3 + 1];
		((AI_CREDIT_TERMS*) out2)->interest_rate_percent = rec[best * 3 + 2];
		return 0x33;
	}
	if (((AI_CREDIT_SHORTFALL_REQUEST*) out1)->kind != 0x12) {
		return 0;
	}
	i = 0x100;
	j = gm_RandomMod(i);
	for (;;) {
		e2 = (BUILDING_RECORD*) ((char*) lpGebaeudeINST + j * 0xa9);
		if (e2->type.c != 0 && e2->slot_index.s16 != *target &&
			((BuildingRow*) lpGebaeudePROT)[e2->type.u8].kind == 5) {
			break;
		}
		i--;
		j = (j + v[0]) % 0x100;
		if (i == 0) {
			return 0;
		}
	}
	n = gm_GenerateLoanOffers((char*) e2, target, 3, rec);
	if (n <= 0) {
		return 0;
	}
	gm_GetLawEntry(0xe, &law);
	for (i = 0; i < n; i++) {
		if ((unsigned int) rec[i * 3] > (unsigned int) ((AI_CREDIT_SHORTFALL_REQUEST*) out1)->credit_shortfall) {
			score[i + 1] = (float) (law.value - 2) / rec[i * 3 + 2] *
						   (rec[i * 3 + 1] * *(float*) AI_CREDIT_RATE_SCALE) * rec[i * 3];
		}
		else {
			score[i + 1] = g_662a94;
		}
	}
	d = flt_0_0;
	best = -1;
	for (i = 0; i < n; i++) {
		if (d < score[i + 1]) {
			d = score[i + 1];
			best = i;
		}
	}
	if (best < 0 || best > 2) {
		return 0;
	}
	((AI_CREDIT_ACTION*) out1)->kind = 4;
	((AI_CREDIT_ACTION*) out1)->lender_building_id = e2->entity_id.s32;
	((AI_CREDIT_ACTION*) out1)->loan_target_building_id = -1;
	((AI_CREDIT_TERMS*) out2)->kind = 0x14;
	((AI_CREDIT_TERMS*) out2)->principal_amount = rec[best * 3];
	((AI_CREDIT_TERMS*) out2)->term_days = rec[best * 3 + 1];
	((AI_CREDIT_TERMS*) out2)->interest_rate_percent = rec[best * 3 + 2];
	return 0x33;
#undef AI_CREDIT_THRESHOLD_1
#undef AI_CREDIT_THRESHOLD_2
#undef AI_CREDIT_THRESHOLD_3
#undef AI_CREDIT_RATE_SCALE
#if defined(REBREW_GOLDDE)
#undef ai_SmallCellSearchSteps
#undef lpGebaeudePROT
#undef lpGebaeudeINST
#endif
}
