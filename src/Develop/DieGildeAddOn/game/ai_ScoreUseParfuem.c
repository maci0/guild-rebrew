#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/client_method_result.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLD 0x0049c0c0 */
/* ADDRESS: GOLDTL 0x0049bb00 */
/* ADDRESS: GOLDDETL 0x0048a540 */
/* ADDRESS: GOLDDE 0x0049c0d0 */
int ai_ScoreUseParfuem(
	float* first_score,
	float* second_score,
	int method_index,
	char* entity,
	int unused,
	int first_result,
	char* second_result
)
{
	GM_LAW_ENTRY st;

	*first_score = 0;
	*second_score = 0;
	if ((int) ((AM_METHOD_RESULT*) second_result)->param < 0x1c ||
		(int) ((AM_METHOD_RESULT*) second_result)->param > 0x22) {
		return 0;
	}
	gm_GetLawEntry(0x11, &st);
	if (st.value) {
		return ai_ComputeActionScore(first_score, second_score, method_index, entity, &st);
	}
	return ai_ComputeBaseActionScore(
		first_score,
		second_score,
		method_index,
		entity,
		unused,
		(void*) first_result,
		second_result
	);
}
