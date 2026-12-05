#include "Develop/DieGildeAddOn/game/client_method_registry.h"
int gm_GetLawEntry(int idx, void* dst);
int ai_ComputeActionScore(float* o0, float* o1, int idx, char* s, int* p4);

/* ADDRESS: GOLDTL 0x0049bd50 */
/* ADDRESS: GOLDDE 0x0048a790 */
int ai_ScoreUseTrank(float* firstScore, float* secondScore, int idx, unsigned char* entity,
	int extra, int* firstResult, int* secondResult)
{
	int lawInfo[9];

	*firstScore = 0.0f;
	*secondScore = 0.0f;
	if (secondResult[4] < 0x1c || secondResult[4] > 0x22)
		return 0;
	gm_GetLawEntry(0x12, lawInfo);
	if (lawInfo[6] != 0)
		return ai_ComputeActionScore(firstScore, secondScore, idx, (char*) entity, lawInfo);
	return ai_ComputeBaseActionScore(firstScore, secondScore, idx, entity, extra,
		firstResult, secondResult);
}
