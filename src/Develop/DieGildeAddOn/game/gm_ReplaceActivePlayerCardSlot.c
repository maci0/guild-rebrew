#include "Develop/DieGildeAddOn/game/game_data.h"


int __cdecl gm_ReplaceCardSlot(void*, int);

/* ADDRESS: GOLDDE 0x00496aa0 */
int __cdecl gm_ReplaceActivePlayerCardSlot(int a1)
{
	return gm_ReplaceCardSlot((gm_CardGameState + 4), a1);
}
