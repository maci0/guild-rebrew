#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/client_method_result.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif


/* ADDRESS: GOLDDE 0x0048d080 */
int ai_ScoreDunkleEcke(float* o1, float* o2, int a3, unsigned short* e, int skip, AM_METHOD_RESULT* firstResult, AM_METHOD_RESULT* secondResult)
{
	AM_METHOD_RESULT b1;
	AM_METHOD_RESULT b2;
	int r;

	*o1 = -1.0e30f;
	*o2 = -1.0e30f;
	if (skip) {
		return 0;
	}
	r = gm_CheckStatLevel(*e, 4);
	if (r != 0 && gm_GetOppositeStatIndex(r) > 2) {
		if (ai_FindDunkleEckeTarget(e, &b1, &b2) != 0) {
			ai_CalculateMatchingMethodEffects(o1, o2, a3, e, 0, firstResult, secondResult);
			*firstResult = b1;
			*secondResult = b2;
			*o1 = *o1 * 6.0f;
			*o2 = *o2 + *o2;
			return 1;
		}
		return 0;
	}
	if (gm_GameTimeHour < 0x14) {
		return 0;
	}
	return ai_ComputeBaseActionScore(o1, o2, a3, e, 0, firstResult, secondResult);
}
