/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004d9120 */
/* ADDRESS: GOLDDE 0x004eaf50 */
int ahm_CalcResearchDuration(char* entity, char* recipe)
{
	int t;

	t = 0x3840 - (int) ((1.0f - *(float*) (recipe + 4)) * -14400.0f);
	return t - (int) (ahm_GetEssenceValue(entity, 0) * t * 0.5f);
}
