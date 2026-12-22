/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0049cdc0 */
/* ADDRESS: GOLDTL 0x0049c800 */
/* ADDRESS: GOLDDETL 0x0048b240 */
/* ADDRESS: GOLDDE 0x0049cdd0 */
int ai_ScoreDrohen(
	float* firstScore,
	float* secondScore,
	int methodIndex,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY law;

	*firstScore = 0.0f;
	*secondScore = 0.0f;
	gm_GetLawEntry(0x13, &law);
	if (law.value != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, methodIndex, (char*) entity, &law);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, methodIndex, entity, extra, firstResult, secondResult);
}
