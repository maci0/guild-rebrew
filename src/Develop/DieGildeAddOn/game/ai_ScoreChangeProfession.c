/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLD 0x0049f4f0 */
/* ADDRESS: GOLDTL 0x0049ef30 */
/* ADDRESS: GOLDDETL 0x0048d960 */
/* ADDRESS: GOLDDE 0x0049f4f0 */
int ai_ScoreChangeProfession(
	float* firstScore,
	float* secondScore,
	int a3,
	unsigned char* e,
	int skip,
	int* firstResult,
	int* secondResult
)
{
	int n;

	*firstScore = -100.0f;
	*secondScore = -100.0f;
	if (skip) {
		*firstScore = -1.0e30f;
		*secondScore = -1.0e30f;
	}
	else if (e[2] == 5 && !e[0x169]) {
		n = gm_GetOppositeStatIndex(e[0x164]);
		if (n >= 3) {
			if (n < 6) {
				if (gm_RandomMod(n - 1)) {
					return ai_ComputeBaseActionScore(firstScore, secondScore, a3, e, 0, firstResult, secondResult);
				}
			}
			else {
				ai_CalculateMatchingMethodEffects(firstScore, secondScore, a3, e, 0, firstResult, secondResult);
				*firstScore = *firstScore + *firstScore;
				*secondScore = *secondScore * 3.0f;
				return 1;
			}
		}
	}
	return 0;
}
