/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>
/* clang-format on */

#pragma intrinsic(log10)

/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int gm_AmountToUnits(int a, unsigned char b);

/* ADDRESS: GOLDTL 0x00493dc0 */
/* ADDRESS: GOLDDETL 0x00482c10 */
/* ADDRESS: GOLDDE 0x004947a0 */
int gm_CalcTrialCourtFee(unsigned short* accuser, unsigned short* accused)
{
	int x;
	int y;
	double v;

	x = gm_CalcPersonWealth(*accuser);
	y = gm_CalcPersonWealth(*accused);
	v = gm_AmountToUnits(y, gm_ActiveTownIndex) + gm_AmountToUnits(x, gm_ActiveTownIndex);
	if (10000.0 > v) {
		v = 10000.0;
	}
	v = v / (log10(v) + 1.0) * 0.1f;
	return (v * 32);
}
