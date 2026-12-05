#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* The inventory start at 0x49d059 is the branch target of the je at
   0x49d03b, not an independent function. The real function entry is
   0x49d030 and its extent runs to the ret at 0x49d0c8 (152 bytes). */
extern int gm_GetLawEntry(int idx, void* out);
extern int ai_ComputeActionScore(float* a1, float* a2, int a3, char* a4, int* s);

/* ADDRESS: GOLDTL 0x0049d030 */
/* ADDRESS: GOLDDE 0x0048ba70 */
int ai_ScoreErpressen(float* firstOut, float* secondOut, int a3, unsigned char* entity,
	int flag, int* firstResult, int* secondResult)
{
	int s[9];
	float* firstScore;
	float* secondScore;

	firstScore = firstOut;
	secondScore = secondOut;
	if (flag != 0) {
		*firstScore = -1.0e30f;
		*secondScore = -1.0e30f;
		return 0;
	}
	*firstScore = 0;
	*secondScore = 0;
	gm_GetLawEntry(0x16, s);
	if (s[6] != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, a3, (char*) entity, s);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, a3, entity, 0,
		firstResult, secondResult);
}
