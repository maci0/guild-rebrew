#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004f97a0 */
/* ADDRESS: GOLDTL 0x004fbd20 */
/* ADDRESS: GOLDDETL 0x004e7970 */
/* ADDRESS: GOLDDE 0x004f97a0 */
unsigned char gm_GetCitySkillAverage(int index)
{
	if (index >= 5) {
		return 0x7e;
	}
	return *(gm_CitySkillAverages + index);
}
