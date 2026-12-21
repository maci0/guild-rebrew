#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/client_method_result.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif

/* ADDRESS: GOLDDETL 0x0048d080 */
/* ADDRESS: GOLDDE 0x0049ec10 */
int ai_ScoreDunkleEcke(
	float* firstScore,
	float* secondScore,
	int method,
	unsigned short* actor,
	int skip,
	AM_METHOD_RESULT* firstResult,
	AM_METHOD_RESULT* secondResult
)
{
	AM_METHOD_RESULT candidateFirst;
	AM_METHOD_RESULT candidateSecond;
	int statLevel;

	*firstScore = -1.0e30f;
	*secondScore = -1.0e30f;
	if (skip) {
		return 0;
	}
	statLevel = gm_CheckStatLevel(*actor, 4);
	if (statLevel != 0 && gm_GetOppositeStatIndex(statLevel) > 2) {
		if (ai_FindDunkleEckeTarget(actor, &candidateFirst, &candidateSecond) != 0) {
			ai_CalculateMatchingMethodEffects(firstScore, secondScore, method, actor, 0, firstResult, secondResult);
			*firstResult = candidateFirst;
			*secondResult = candidateSecond;
			*firstScore = *firstScore * 6.0f;
			*secondScore = *secondScore + *secondScore;
			return 1;
		}
		return 0;
	}
	if (gm_GameTimeHour < 0x14) {
		return 0;
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, method, actor, 0, firstResult, secondResult);
}
