#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x004831b0 */
/* ADDRESS: GOLDDE 0x00494d40 */
int gm_CalcBecircenFavor(unsigned short* a, unsigned short* b, int k)
{
	int d;

	d = amt_GetEffectiveRoleLevel(*a, 0);
	d = (d - amt_GetEffectiveRoleLevel(*b, 0) + 10) * k * 3;
	return (d * 0.33333334f);
}
