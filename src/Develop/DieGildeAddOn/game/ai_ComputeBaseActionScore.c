#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

extern AM_METHOD am_Methods[];

/* ADDRESS: GOLDTL 0x004a4410 */
/* ADDRESS: GOLDDETL 0x00492e10 */
/* ADDRESS: GOLD 0x004a49a0 */
/* ADDRESS: GOLDDE 0x004a49a0 */
int ai_ComputeBaseActionScore(
	float* first_score,
	float* second_score,
	int method_index,
	void* actor,
	int unused,
	void* firstResult,
	void* secondResult
)
{
	const ENTITY_RECORD* entity = actor;
	AM_METHOD* method;
	float matching_divisor;
	float other_divisor;
	int has_relevant_effect;
	int i;

	*first_score = 0;
	*second_score = 0;
	method = &am_Methods[method_index];
	if (method->flags & entity->method_eligibility_mask) {
		matching_divisor = 40.0f;
		other_divisor = 50.0f;
		has_relevant_effect = 1;
	}
	else {
		matching_divisor = 50.0f;
		other_divisor = 100.0f;
		has_relevant_effect = 0;
	}
	for (i = 0; !has_relevant_effect && i < 4; i++) {
		if (method->effects[i].type == entity->current_drive_id && method->effects[i].value > 0.0f) {
			has_relevant_effect = 1;
		}
	}
	for (i = 0; !has_relevant_effect && i < 4; i++) {
		if (method->other_effects[i].type == entity->current_drive_id && method->other_effects[i].value > 0.0f) {
			has_relevant_effect = 1;
		}
	}
	for (i = 0; i < 4; i++) {
		*first_score +=
			method->effects[i].type == entity->current_drive_id
				? method->effects[i].value / matching_divisor * entity->drives[method->effects[i].type].score
				: method->effects[i].value / other_divisor * entity->drives[method->effects[i].type].score;
		*second_score +=
			method->other_effects[i].type == entity->current_drive_id
				? method->other_effects[i].value / matching_divisor *
					  entity->drives[method->other_effects[i].type].score
				: method->other_effects[i].value / other_divisor * entity->drives[method->other_effects[i].type].score;
	}
	return has_relevant_effect;
}
