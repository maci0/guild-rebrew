/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
/* The inventory start at 0x49d059 is the branch target of the je at
   0x49d03b, not an independent function. The real function entry is
   0x49d030 and its extent runs to the ret at 0x49d0c8 (152 bytes). */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0049d5f0 */
/* ADDRESS: GOLDTL 0x0049d030 */
/* ADDRESS: GOLDDETL 0x0048ba70 */
/* ADDRESS: GOLDDE 0x0049d600 */
int ai_ScoreErpressen(
	float* firstOut,
	float* secondOut,
	int a3,
	unsigned char* entity,
	int flag,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY law;
	float* firstScore;
	float* secondScore;

	firstScore = firstOut;
	secondScore = secondOut;
	if (flag != 0) {
		*firstScore = -1.0e30f;
		*secondScore = -1.0e30f;
		return 0;
	}
	*firstScore = 0;
	*secondScore = 0;
	gm_GetLawEntry(0x16, &law);
	if (law.value != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, a3, (char*) entity, &law);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, a3, entity, 0, firstResult, secondResult);
}
