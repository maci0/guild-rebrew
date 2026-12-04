#include "Develop/DieGildeAddOn/game/game_data.h"

int __cdecl gm_HasMatchingLawEntry(int a)
{
	return gm_FindMatchingLawEntry(a) >= 0;
}
