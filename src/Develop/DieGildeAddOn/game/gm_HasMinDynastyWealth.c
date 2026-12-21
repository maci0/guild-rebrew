/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int gm_AmountToUnits(int, char);

/* ADDRESS: GOLDTL 0x004b4760 */
/* ADDRESS: GOLDDETL 0x004a2a50 */
/* ADDRESS: GOLDDE 0x004b45f0 */
int gm_HasMinDynastyWealth(short* e, char* thr)
{
	return gm_AmountToUnits(gm_CalcPersonWealth(*e), (*(char*) &gm_ActiveTownIndex)) >= *(int*) (thr + 0x14);
}
