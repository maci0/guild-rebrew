#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_1_0;
extern float flt_neg_14400_0;


/* ADDRESS: GOLDDE 0x004d9120 */
int __cdecl ahm_CalcResearchDuration(char* entity, char* recipe)
{
	int t;

	t = 0x3840 - (int) ((flt_1_0 - *(float*) (recipe + 4)) * flt_neg_14400_0);
	return t - (int) (ahm_GetEssenceValue(entity, 0) * t * flt_0_5);
}
