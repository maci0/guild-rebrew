/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004973e0 */
/* ADDRESS: GOLDTL 0x00496dc0 */
/* ADDRESS: GOLDDETL 0x00485860 */
/* ADDRESS: GOLDDE 0x004973f0 */
int ai_ScoreAmtsbewerbung(
	float* o1,
	float* o2,
	int actionIdx,
	unsigned char* entity,
	int skip,
	int* firstResult,
	int* secondResult
)
{
	float scale;

	if (skip) {
		*o1 = -1.0e30f;
		*o2 = -1.0e30f;
		return 0;
	}
	*o1 = 0;
	*o2 = 0;
	if (entity[0x167] && !entity[0x166]) {
		scale = 10.0f;
	}
	else {
		scale = 1.0f;
	}
	ai_ComputeBaseActionScore(o1, o2, actionIdx, entity, 0, firstResult, secondResult);
	*o1 = scale * *o1;
	*o2 = scale * *o2;
	return 1;
}
