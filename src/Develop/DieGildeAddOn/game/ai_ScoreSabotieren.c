#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
typedef struct Stat {
	int v[9];
} Stat;

void gm_GetLawEntry(int a, Stat* st);
int ai_ComputeActionScore(float* o1, float* o2, int a3, char* e, int* st);

/* ADDRESS: GOLD 0x004995c0 */
/* ADDRESS: GOLDTL 0x00499000 */
/* ADDRESS: GOLDDE 0x00487a40 */
int ai_ScoreSabotieren(float* firstScore, float* secondScore, int idx,
	unsigned char* entity, int extra, int* firstResult, int* secondResult)
{
	Stat st;

	*firstScore = 0;
	*secondScore = 0;
	gm_GetLawEntry(0x18, &st);
	if (st.v[6] && (entity[2] != 5 || !(entity[0x1c8] & 2))) {
		return ai_ComputeActionScore(firstScore, secondScore, idx, (char*) entity, st.v);
	}
	return ai_ComputeBaseActionScore(firstScore, secondScore, idx, entity, extra,
		firstResult, secondResult);
}
