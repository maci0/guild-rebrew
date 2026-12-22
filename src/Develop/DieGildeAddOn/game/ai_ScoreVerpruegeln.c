/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00499b70 */
/* ADDRESS: GOLDTL 0x004995b0 */
/* ADDRESS: GOLDDETL 0x00487ff0 */
/* ADDRESS: GOLDDE 0x00499b80 */
int ai_ScoreVerpruegeln(
	float* outFirst,
	float* outSecond,
	int methodIndex,
	unsigned char* entity,
	int extra,
	int* firstResult,
	int* secondResult
)
{
	GM_LAW_ENTRY actionDef;

	*outFirst = 0.0f;
	*outSecond = 0.0f;
	gm_GetLawEntry(0x15, &actionDef);
	if (actionDef.value && (entity[2] != 5 || !(entity[0x1c8] & 2))) {
		return ai_ComputeActionScore(outFirst, outSecond, methodIndex, (char*) entity, &actionDef);
	}
	return ai_ComputeBaseActionScore(outFirst, outSecond, methodIndex, entity, extra, firstResult, secondResult);
}
