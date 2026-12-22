/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0049d040 */
/* ADDRESS: GOLDTL 0x0049ca80 */
/* ADDRESS: GOLDDETL 0x0048b4c0 */
/* ADDRESS: GOLDDE 0x0049d050 */
int ai_ScorePamphlete(
	float* firstScore,
	float* secondScore,
	int a3,
	unsigned char* entity,
	int skip,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY law;

	if (skip != 0) {
		*firstScore = -1.0e30f;
		*secondScore = -1.0e30f;
		return 0;
	}
	*firstScore = 0;
	*secondScore = 0;
	gm_GetLawEntry(3, &law);
	if (law.value != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, a3, (char*) entity, &law);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, a3, entity, 0, firstResult, secondResult);
}
