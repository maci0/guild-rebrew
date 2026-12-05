#include "Develop/DieGildeAddOn/game/client_method_registry.h"
int gm_GetLawEntry(int, void*);
int ai_ComputeActionScore(float*, float*, int, char*, int*);

/* ADDRESS: GOLDTL 0x0049ca80 */
/* ADDRESS: GOLDDE 0x0048b4c0 */
int ai_ScorePamphlete(float* firstScore, float* secondScore, int a3, unsigned char* entity,
	int skip, int* firstResult, int* secondResult)
{
	int local[9];

	if (skip != 0) {
		*firstScore = -1.0e30f;
		*secondScore = -1.0e30f;
		return 0;
	}
	*firstScore = 0;
	*secondScore = 0;
	gm_GetLawEntry(3, local);
	if (local[6] != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, a3, (char*) entity, local);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, a3, entity, 0,
		firstResult, secondResult);
}
