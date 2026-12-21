#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x004a31f0 */
/* ADDRESS: GOLDDE 0x004b4d90 */
int gm_HasZeroWeightedLawFactor(const void* entity, const void* mission_spec)
{
	int law_values[12];

	(void) entity;
	(void) mission_spec;

	if (gm_CalcWeightedLawFactor(law_values) == 0.0f) {
		return 1;
	}
	return 0;
}
