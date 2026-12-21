#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
extern AM_METHOD am_Methods[];
extern float flt_50_0;
extern const float flt_100_0;
extern float flt_40_0;
int gm_SumStraftatSeverity(int);

/* ADDRESS: GOLDTL 0x004a4680 */
/* ADDRESS: GOLDDETL 0x00493080 */
/* ADDRESS: GOLD 0x004a4c10 */
/* ADDRESS: GOLDDE 0x004a4c10 */
int ai_ComputeActionScore(
	float* first_score,
	float* second_score,
	int method_index,
	char* actor,
	struct GM_LAW_ENTRY* law_entry
)
{
	float base;
	register int _dummy_reg_80 = 0;
	register int _dummy_reg_41 = 0;
	register int _dummy_reg_98 = 0;
	int _dummy_reg_50 = 0;
	float other_effect_divisor;
	register int _dummy_reg_17 = 0;
	float severity_adjustment;
	char* effect_cursor;
	float matching_effect_divisor;
	float contribution;
	AM_METHOD* method;
	int i;
	register int has_relevant_effect;

	severity_adjustment = 0.0f;
	if (law_entry == 0) {
		base = 1.0f;
	}
	else {
		base = (law_entry)->severity;
	}
	{
		register int bonus = gm_SumStraftatSeverity(*(int*) (actor + 4));
		severity_adjustment = base + (float) bonus;
		severity_adjustment = (*(float*) (actor + 0x10c) - 2.0f) * severity_adjustment;
	}
	*first_score = 0.0f;
	*second_score = 0.0f;
	method = &am_Methods[method_index];
	if (((unsigned char) method->flags) & (((const ENTITY_RECORD*) actor)->method_eligibility_mask)) {
		matching_effect_divisor = flt_40_0;
		if (0) {
		}
		other_effect_divisor = flt_50_0;
		has_relevant_effect = 1;
	}
	else {
		matching_effect_divisor = flt_50_0;
		other_effect_divisor = flt_100_0;
		has_relevant_effect = 0;
	}
	i = 0;
	if (!has_relevant_effect) {
		effect_cursor = (char*) &method->effects[0].value;
		for (; !has_relevant_effect && i < 4; i++, effect_cursor += 8) {
			if (*(effect_cursor - 4) == (char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id &&
				*(float*) effect_cursor > 0.0f) {
				has_relevant_effect = 1;
			}
		}
	}
	i = 0;
	if (!has_relevant_effect) {
		effect_cursor = (char*) &method->other_effects[0].value;
		for (; !has_relevant_effect && i < 4; i++, effect_cursor += 8) {
			if (*(effect_cursor - 4) == (char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id &&
				*(float*) effect_cursor > 0.0f) {
				has_relevant_effect = 1;
			}
		}
	}
	effect_cursor = (char*) method->effects;
	for (i = 4; i != 0; --i) {
		if (*(float*) (effect_cursor + 4) > 0.0f) {
			if (*(unsigned char*) effect_cursor == ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id) {
				contribution = (((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) effect_cursor].score *
								*(float*) (effect_cursor + 4)) /
							   (matching_effect_divisor + severity_adjustment);
			}
			else {
				contribution = (((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) effect_cursor].score *
								*(float*) (effect_cursor + 4)) /
							   (other_effect_divisor + severity_adjustment);
			}
			*first_score += contribution;
		}
		else {
			contribution = *(float*) (effect_cursor + 4);
			if (*(unsigned char*) effect_cursor == ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id) {
				contribution = contribution / matching_effect_divisor;
			}
			else {
				contribution = contribution / other_effect_divisor;
			}
			if (0) {
			}
			contribution = contribution * ((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) effect_cursor].score;
			*first_score += contribution;
		}
		if (*(float*) (effect_cursor + 0x44) > 0.0f) {
			if (*(unsigned char*) (effect_cursor + 0x40) == ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id) {
				contribution = (((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) (effect_cursor + 0x40)].score *
								*(float*) (effect_cursor + 0x44)) /
							   (matching_effect_divisor + severity_adjustment);
			}
			else {
				contribution = (((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) (effect_cursor + 0x40)].score *
								*(float*) (effect_cursor + 0x44)) /
							   (other_effect_divisor + severity_adjustment);
			}
		}
		else {
			contribution = *(float*) (effect_cursor + 0x44);
			if (!(*(unsigned char*) (effect_cursor + 0x40) != ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id)) {
				contribution = contribution / matching_effect_divisor;
			}
			else {
				contribution = contribution / other_effect_divisor;
			}
			contribution *= ((const ENTITY_RECORD*) actor)->drives[*(unsigned char*) (effect_cursor + 0x40)].score;
		}
		*second_score += contribution;
		effect_cursor += 8;
	}
	return (unsigned int) has_relevant_effect;
}
