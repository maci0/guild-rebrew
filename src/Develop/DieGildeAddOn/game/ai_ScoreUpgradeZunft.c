#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
char* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLDTL 0x004a03d0 */
/* ADDRESS: GOLDDETL 0x0048ee00 */
/* ADDRESS: GOLDDE 0x004a0990 */
int ai_ScoreUpgradeZunft(
	float* o1,
	float* o2,
	int methodIndex,
	unsigned char* e,
	int a5,
	int* firstResult,
	int* secondResult
)
{
	unsigned char kind;
	char* found;

	*o1 = -100.0f;
	*o2 = -100.0f;
	kind = e[0x169];
	if (kind < 0x1e && kind > 0x21) {
		return 0;
	}
	if (kind == 0x1e) {
		found = gm_StartFilteredEntitySearch(1, 5, 0x17);
	}
	else if (kind == 0x1f) {
		found = gm_StartFilteredEntitySearch(1, 5, 0x18);
	}
	else if (kind == 0x20) {
		found = gm_StartFilteredEntitySearch(1, 5, 0x19);
	}
	else {
		found = gm_StartFilteredEntitySearch(1, 5, 0x1a);
	}
	if (!found) {
		return 0;
	}
	if (found[0x5c] < gm_RandomMod(0x10) + 0x32) {
		ai_CalculateMatchingMethodEffects(o1, o2, methodIndex, e, a5, firstResult, secondResult);
		*o1 = *o1 * 3.0f;
		*o2 = *o2 * 3.0f;
		return 1;
	}
	return ai_ComputeBaseActionScore(o1, o2, methodIndex, e, a5, firstResult, secondResult);
}
