#include "gm_torture_multiplier.h"

extern const GM_TORTURE_MULTIPLIER gm_TortureMultipliers[7];

#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDTL 0x00493ee0 */
int gm_CalcTortureCost(unsigned short* entityA, unsigned short* entityB, int key)
{
	int baseCost;
	int i;

	baseCost = ((gm_CalcPersonWealth(*entityA) + gm_CalcPersonWealth(*entityB)) * 0.0005f);
	for (i = 0; i < 7; i++) {
		if (gm_TortureMultipliers[i].key == key) {
			return gm_TortureMultipliers[i].mult * baseCost;
		}
	}
	return baseCost * 10;
}
