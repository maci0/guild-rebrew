#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

typedef struct Stat0049c800 {
	int v[9];
} Stat0049c800;

extern void gm_GetLawEntry(int a, Stat0049c800* p);
extern int ai_ComputeActionScore(float* a0, float* a1, int a2, char* a3, int* p);


/* ADDRESS: GOLDTL 0x0049c800 */
/* ADDRESS: GOLDDE 0x0048b240 */
int ai_ScoreDrohen(float* firstScore, float* secondScore, int methodIndex,
	unsigned char* entity, int extra, int* firstResult, int* secondResult)
{
	Stat0049c800 st;

	*firstScore = 0.0f;
	*secondScore = 0.0f;
	gm_GetLawEntry(0x13, &st);
	if (st.v[6] != 0) {
		return ai_ComputeActionScore(firstScore, secondScore, methodIndex, (char*) entity, st.v);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, methodIndex, entity,
		extra, firstResult, secondResult);
}
