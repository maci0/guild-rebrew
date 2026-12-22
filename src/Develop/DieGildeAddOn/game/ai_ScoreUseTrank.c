/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0049c310 */
/* ADDRESS: GOLDTL 0x0049bd50 */
/* ADDRESS: GOLDDETL 0x0048a790 */
/* ADDRESS: GOLDDE 0x0049c320 */
int ai_ScoreUseTrank(
	float* firstScore,
	float* secondScore,
	int idx,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY lawInfo;

	*firstScore = 0.0f;
	*secondScore = 0.0f;
	if (secondResult[4] < 0x1c || secondResult[4] > 0x22) {
		return 0;
	}
	gm_GetLawEntry(0x12, &lawInfo);
	if (lawInfo.value != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, idx, (char*) entity, &lawInfo);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, idx, entity, extra, firstResult, secondResult);
}
