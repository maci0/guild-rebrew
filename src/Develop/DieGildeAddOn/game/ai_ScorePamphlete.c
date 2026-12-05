#include "Develop/DieGildeAddOn/game/client_method_registry.h"
int gm_GetLawEntry(int, void*);
int ai_ComputeActionScore(void*, void*, int, int, void*);

/* ADDRESS: GOLDTL 0x0049ca80 */
/* ADDRESS: GOLDDE 0x0048b4c0 */
int ai_ScorePamphlete(int* firstScore, int* secondScore, int a3, int a4, int a5, int a6, int a7)
{
	char local[0x24];

	if (a5 != 0) {
		*firstScore = 0xf149f2ca;
		*secondScore = 0xf149f2ca;
		return 0;
	}
	*firstScore = 0;
	*secondScore = 0;
	gm_GetLawEntry(3, local);
	if (*(int*) (local + 0x18) != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, a3, a4, local);
	}
	return ai_ComputeBaseActionScore((float*) firstScore, (float*) secondScore, a3,
		(void*) a4, 0, (void*) a6, (void*) a7);
}
