/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char dbl_0_006[];

/* ADDRESS: GOLD 0x0047dcf0 */
/* ADDRESS: GOLDTL 0x0047d1b0 */
/* ADDRESS: GOLDDETL 0x0046c170 */
/* ADDRESS: GOLDDE 0x0047dd00 */
int ai_GetMaxActiveTradeActions(void)
{
	int v;

	v = (*(float*) ((char*) &gm_TargetCityPopulation) * *(double*) dbl_0_006);
	if (v < 5) {
		return 5;
	}
	if (v > 0x10) {
		return 0x10;
	}
	return v;
}
