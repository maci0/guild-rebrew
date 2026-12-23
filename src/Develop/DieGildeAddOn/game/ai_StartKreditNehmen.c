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

static const float flt_neg_1_0 = -1.0f;
extern float flt_0_0;

extern unsigned short gm_RandomMod(int);
extern char* he_StartHandlungSearch(int, int, int, int, int);
extern char* he_fn_Handlung(void);
extern int gm_GenerateLoanOffers(char*, short*, int, int*);
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLD 0x0049eec0 */
/* ADDRESS: GOLDTL 0x0049e900 */
/* ADDRESS: GOLDDETL 0x0048d330 */
/* ADDRESS: GOLDDE 0x0049eec0 */
int ai_StartKreditNehmen(int code, short* target, char* ent, char* out1, char* out2)
{
#if defined(REBREW_GOLDDETL)
#define AI_CREDIT_THRESHOLD_1 0x617268
#define AI_CREDIT_THRESHOLD_2 0x617264
#define AI_CREDIT_THRESHOLD_3 0x617260
#define AI_CREDIT_RATE_SCALE 0x615cbc
#elif defined(REBREW_GOLD)
#define AI_CREDIT_THRESHOLD_1 0x5ed0e0
#define AI_CREDIT_THRESHOLD_2 0x5ed0dc
#define AI_CREDIT_THRESHOLD_3 0x5ed0d8
#define AI_CREDIT_RATE_SCALE 0x5ebbfc
#else
#define AI_CREDIT_THRESHOLD_1 0x664378
#define AI_CREDIT_THRESHOLD_2 0x664374
#define AI_CREDIT_THRESHOLD_3 0x664370
#define AI_CREDIT_RATE_SCALE 0x662dbc
#endif
	int step_and_thresholds[4];
	int offer_terms[9];
	GM_LAW_ENTRY law;
	float score[4];
	int offer_count;
	int remaining_slots;
	int building_index;
	int active_action_count;
	int offer_index;
	float threshold_scale;
	int best_offer;
	BUILDING_RECORD* target_building;
	BUILDING_RECORD* lender;
	BuildingRow* building_prototype;
	float best_score;

	step_and_thresholds[0] = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
	if (((char*) target)[2] == 3) {
		return 0;
	}
	if (code != 0x33 && code != 0x13 && code != 0x10 && code != 0x11) {
		return 0;
	}
	active_action_count = 0;
	if (he_StartHandlungSearch(2, 0, 0x23, 2, *(unsigned short*) target) != 0) {
		do {
			active_action_count++;
		} while (he_fn_Handlung() != 0);
	}
	if (gm_RandomMod(10) < active_action_count + 1) {
		return 0;
	}
	if (code == 0x33) {
		threshold_scale = (10 - MIN(MAX((gm_GameTimeHour & 0xffff) - 8, 0), 10)) * 0.1f;
		threshold_scale = threshold_scale * threshold_scale;
		step_and_thresholds[1] = (*(float*) AI_CREDIT_THRESHOLD_1 * threshold_scale);
		step_and_thresholds[2] = (*(float*) AI_CREDIT_THRESHOLD_2 * threshold_scale);
		step_and_thresholds[3] = (threshold_scale * *(float*) AI_CREDIT_THRESHOLD_3);
		remaining_slots = 0x100;
		building_index = gm_RandomMod(remaining_slots);
		for (;;) {
			target_building = (BUILDING_RECORD*) ((char*) lpGebaeudeINST + building_index * 0xa9);
			if (target_building->type.c != 0 && target_building->slot_index.s16 == *target) {
				building_prototype = &((BuildingRow*) lpGebaeudePROT)[target_building->type.u8];
				if (((1 << building_prototype->kind) & 0x7d4390) != 0 &&
					target_building->ai_budget_allowance < step_and_thresholds[building_prototype->level]) {
					break;
				}
			}
			remaining_slots--;
			building_index = (building_index + step_and_thresholds[0]) % 0x100;
			if (remaining_slots == 0) {
				return 0;
			}
		}
		remaining_slots = 0x100;
		building_index = gm_RandomMod(remaining_slots);
		for (;;) {
			lender = (BUILDING_RECORD*) ((char*) lpGebaeudeINST + building_index * 0xa9);
			if (lender->type.c != 0 && lender->slot_index.s16 != *target &&
				((BuildingRow*) lpGebaeudePROT)[lender->type.u8].kind == 5) {
				break;
			}
			remaining_slots--;
			building_index = (building_index + step_and_thresholds[0]) % 0x100;
			if (remaining_slots == 0) {
				return 0;
			}
		}
		offer_count = gm_GenerateLoanOffers((char*) lender, target, 3, offer_terms);
		if (offer_count <= 0) {
			return 0;
		}
		gm_GetLawEntry(0xe, &law);
		for (offer_index = 0; offer_index < offer_count; offer_index++) {
			score[offer_index + 1] = (float) (law.value - 2) / offer_terms[offer_index * 3 + 2] *
									 (offer_terms[offer_index * 3 + 1] * *(float*) AI_CREDIT_RATE_SCALE) *
									 offer_terms[offer_index * 3];
		}
		best_score = flt_0_0;
		best_offer = -1;
		for (offer_index = 0; offer_index < offer_count; offer_index++) {
			if (best_score < score[offer_index + 1]) {
				best_score = score[offer_index + 1];
				best_offer = offer_index;
			}
		}
		/* Preserve the measured native bounds check. */
		if (best_offer < 0) {
			if (best_offer > 2) {
				return 0;
			}
		}
		((AI_CREDIT_ACTION*) out1)->kind = 4;
		((AI_CREDIT_ACTION*) out1)->lender_building_id = lender->entity_id.s32;
		((AI_CREDIT_ACTION*) out1)->loan_target_building_id = target_building->entity_id.s32;
		((AI_CREDIT_TERMS*) out2)->kind = 0x14;
		((AI_CREDIT_TERMS*) out2)->principal_amount = offer_terms[best_offer * 3];
		((AI_CREDIT_TERMS*) out2)->term_days = offer_terms[best_offer * 3 + 1];
		((AI_CREDIT_TERMS*) out2)->interest_rate_percent = offer_terms[best_offer * 3 + 2];
		return 0x33;
	}
	if (((AI_CREDIT_SHORTFALL_REQUEST*) out1)->kind != 0x12) {
		return 0;
	}
	remaining_slots = 0x100;
	building_index = gm_RandomMod(remaining_slots);
	for (;;) {
		lender = (BUILDING_RECORD*) ((char*) lpGebaeudeINST + building_index * 0xa9);
		if (lender->type.c != 0 && lender->slot_index.s16 != *target &&
			((BuildingRow*) lpGebaeudePROT)[lender->type.u8].kind == 5) {
			break;
		}
		remaining_slots--;
		building_index = (building_index + step_and_thresholds[0]) % 0x100;
		if (remaining_slots == 0) {
			return 0;
		}
	}
	offer_count = gm_GenerateLoanOffers((char*) lender, target, 3, offer_terms);
	if (offer_count <= 0) {
		return 0;
	}
	gm_GetLawEntry(0xe, &law);
	for (offer_index = 0; offer_index < offer_count; offer_index++) {
		if ((unsigned int) offer_terms[offer_index * 3] >
			(unsigned int) ((AI_CREDIT_SHORTFALL_REQUEST*) out1)->credit_shortfall) {
			score[offer_index + 1] = (float) (law.value - 2) / offer_terms[offer_index * 3 + 2] *
									 (offer_terms[offer_index * 3 + 1] * *(float*) AI_CREDIT_RATE_SCALE) *
									 offer_terms[offer_index * 3];
		}
		else {
			score[offer_index + 1] = flt_neg_1_0;
		}
	}
	best_score = flt_0_0;
	best_offer = -1;
	for (offer_index = 0; offer_index < offer_count; offer_index++) {
		if (best_score < score[offer_index + 1]) {
			best_score = score[offer_index + 1];
			best_offer = offer_index;
		}
	}
	if (best_offer < 0 || best_offer > 2) {
		return 0;
	}
	((AI_CREDIT_ACTION*) out1)->kind = 4;
	((AI_CREDIT_ACTION*) out1)->lender_building_id = lender->entity_id.s32;
	((AI_CREDIT_ACTION*) out1)->loan_target_building_id = -1;
	((AI_CREDIT_TERMS*) out2)->kind = 0x14;
	((AI_CREDIT_TERMS*) out2)->principal_amount = offer_terms[best_offer * 3];
	((AI_CREDIT_TERMS*) out2)->term_days = offer_terms[best_offer * 3 + 1];
	((AI_CREDIT_TERMS*) out2)->interest_rate_percent = offer_terms[best_offer * 3 + 2];
	return 0x33;
#undef AI_CREDIT_THRESHOLD_1
#undef AI_CREDIT_THRESHOLD_2
#undef AI_CREDIT_THRESHOLD_3
#undef AI_CREDIT_RATE_SCALE
#if defined(REBREW_GOLDDETL)
#undef ai_SmallCellSearchSteps
#undef lpGebaeudePROT
#undef lpGebaeudeINST
#endif
}
