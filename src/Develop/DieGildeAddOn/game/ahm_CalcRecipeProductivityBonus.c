/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004d9300 */
/* ADDRESS: GOLDDE 0x004eb130 */
float ahm_CalcRecipeProductivityBonus(char* entity, int key)
{
	float* e;

	e = (float*) ahm_FindRecipeSlotImpl(entity, key);
	if (ahm_CheckFlag(entity) == 0) {
		return 1.0f;
	}
	if (e == 0) {
		return 1.0f;
	}
	return ahm_GetEssenceValue(entity, 1) * e[1] + 1.0f;
}
