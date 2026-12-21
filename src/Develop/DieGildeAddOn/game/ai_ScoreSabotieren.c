/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004995c0 */
/* ADDRESS: GOLDTL 0x00499000 */
/* ADDRESS: GOLDDETL 0x00487a40 */
/* ADDRESS: GOLDDE 0x004995d0 */
int ai_ScoreSabotieren(
	float* firstScore,
	float* secondScore,
	int idx,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY law;

	*firstScore = 0;
	*secondScore = 0;
	gm_GetLawEntry(0x18, &law);
	if (law.value && (entity[2] != 5 || !(entity[0x1c8] & 2))) {
		return ai_ComputeActionScore(firstScore, secondScore, idx, (char*) entity, &law);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, idx, entity, extra, firstResult, secondResult);
}
