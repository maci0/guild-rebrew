/* clang-format off */
extern float flt_1_0;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern float flt_neg_14400_0;

/* ADDRESS: GOLDDETL 0x004d9120 */
/* ADDRESS: GOLDDE 0x004eaf50 */
int ahm_CalcResearchDuration(char* entity, char* recipe)
{
	int t;

	t = 0x3840 - (int) ((flt_1_0 - *(float*) (recipe + 4)) * flt_neg_14400_0);
	return t - (int) (ahm_GetEssenceValue(entity, 0) * t * flt_0_5);
}
