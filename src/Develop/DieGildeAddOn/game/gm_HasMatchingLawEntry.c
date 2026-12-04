#include "Develop/DieGildeAddOn/game/game_data.h"

int gm_HasMatchingLawEntry(int a)
{
	return gm_FindMatchingLawEntry(a) >= 0;
}
