/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
extern double dbl_0_4_f32;

float gm_GetCityStatsSummary(char* p);

/* ADDRESS: GOLDTL 0x0049d220 */
/* ADDRESS: GOLDDETL 0x0048bc60 */
/* ADDRESS: GOLDDE 0x0049d7f0 */
/* ADDRESS: GOLD 0x0049d7e0 */
int ai_ScoreBuergermeister(
	float* scoreFirst,
	float* scoreSecond,
	int a2,
	unsigned char* candidateRecord,
	int a4,
	int* firstResult,
	int* secondResult
)
{
	float buf[10];
	float t;

	if (candidateRecord[0x166] != 0xf) {
		*scoreFirst = -1e30f;
		*scoreSecond = -1e30f;
		return 0;
	}
	*scoreFirst = 0.0f;
	*scoreSecond = 0.0f;
	gm_GetCityStatsSummary((char*) buf);
	if ((float) ((*(float*) (candidateRecord + 0x100) - 2.0) * dbl_0_4_f32) < buf[3]) {
		ai_CalculateMatchingMethodEffects(scoreFirst, scoreSecond, a2, candidateRecord, a4, firstResult, secondResult);
		t = *scoreFirst;
		*scoreFirst = t * flt_3_0;
		t = *scoreSecond;
		*scoreSecond = t * flt_3_0;
		return 1;
	}
	return ai_ComputeBaseActionScore(scoreFirst, scoreSecond, a2, candidateRecord, a4, firstResult, secondResult);
}
