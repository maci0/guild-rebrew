/* gm_ReplacePlayerCardSlot -- gm_ReplaceCardSlot(*0xf83654 + 4, arg). */

#include "Develop/DieGildeAddOn/game/game_data.h"

int gm_ReplaceCardSlot(int, int);

/* ADDRESS: GOLDDE 0x004a8630 */
void gm_ReplacePlayerCardSlot(int slotIdx)
{
	gm_ReplaceCardSlot(*(int*) &gm_CardGameState + 4, slotIdx);
}
