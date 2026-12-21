extern float gv_GraveOwnerShare[];

#ifndef REBREW_SERVERDE
#include "Develop/DieGildeAddOn/game/spiel.h"
#endif

/* ADDRESS: GOLDDETL 0x004e0610 */
/* ADDRESS: GOLDDE 0x004f2440 */
int gv_CalcGraveUpgradePrice(int entity, int currentTier, int targetTier, int* ownerShareOut)
{
	int first;
	int result;

	first = gv_CalcGravePrice(entity, 100, currentTier, 1, &currentTier);
	result = gv_CalcGravePrice(entity, 100, targetTier, 1, &currentTier) - first / 2;
	*ownerShareOut = (result * gv_GraveOwnerShare[targetTier]);
	return result;
}
