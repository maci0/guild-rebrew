#include "Develop/DieGildeAddOn/game/game_data.h"
void gm_UpdateCityEconomyStats(void*);

/* ADDRESS: GOLD 0x004cb7c0 */
/* ADDRESS: GOLDTL 0x004cc340 */
/* ADDRESS: GOLDDETL 0x004b9b20 */
/* ADDRESS: GOLDDE 0x004cb7c0 */
int cm_ExUpdateCityEconomy(char* p, char* out)
{
	gm_UpdateCityEconomyStats(p + 0x10);
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
