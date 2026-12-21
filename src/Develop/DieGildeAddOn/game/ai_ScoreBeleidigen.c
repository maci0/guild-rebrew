#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLD 0x0049d4a0 */
/* ADDRESS: GOLDTL 0x0049cee0 */
/* ADDRESS: GOLDDETL 0x0048b920 */
/* ADDRESS: GOLDDE 0x0049d4b0 */
int ai_ScoreBeleidigen(
	float* first_score,
	float* second_score,
	int method_index,
	char* entity,
	int skip,
	int first_result,
	int second_result
)
{
	GM_LAW_ENTRY st;

	if (skip) {
		*first_score = -1.0e30f;
		*second_score = -1.0e30f;
		return 0;
	}
	*first_score = 0;
	*second_score = 0;
	gm_GetLawEntry(4, &st);
	if (st.value) {
		return ai_ComputeActionScore(first_score, second_score, method_index, entity, &st);
	}
	return ai_ComputeBaseActionScore(
		first_score,
		second_score,
		method_index,
		entity,
		0,
		(void*) first_result,
		(void*) second_result
	);
}
