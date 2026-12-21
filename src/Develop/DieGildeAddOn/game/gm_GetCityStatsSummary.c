/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"



#include <string.h>
/* clang-format on */

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLDDETL 0x004e7fd0 */
/* ADDRESS: GOLDDE 0x004f9e00 */
float gm_GetCityStatsSummary(char* p)
{
	float v;

	if (p == 0) {
		return flt_0_0;
	}
	memcpy(p, gm_CityStatsBuffer, 40);
	v = *(float*) (p + 0x24);
	*(int*) (p + 0x18) = *(int*) ((char*) &gm_CityPopulation);
	return v;
}
