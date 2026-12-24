#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLDDETL 0x004e8090 */
/* ADDRESS: GOLDDE 0x004f9ec0 */
float gm_GetJusticeRating(void)
{
	float w[7] = {0.3f, 0.25f, 0.12f, 0.1f, 0.05f, 0.08f, 0.1f};
	float sum = 0.0f;
	GM_LAW_ENTRY info;
	float lo;
	float t;
	int k;

	for (k = 9; k <= 0xf; k++) {
		gm_GetLawEntry(k, &info);
		lo = info.minimum;
		t = ((1.0 - (info.value - lo) / (info.maximum - lo)) * w[k - 9]);
		sum += t;
	}
	return t + sum;
}
