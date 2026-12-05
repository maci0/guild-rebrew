

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

void gm_ComputeLawNormalizedRatios(float* out)
{
	GM_LAW_ENTRY buf;
	int i;
	float lo;

	for (i = 9; i <= 15; i++) {
		gm_GetLawEntry(i, &buf);
		lo = buf.minimum;
		out[i] = (buf.value - lo) / (buf.maximum - lo);
	}
}
