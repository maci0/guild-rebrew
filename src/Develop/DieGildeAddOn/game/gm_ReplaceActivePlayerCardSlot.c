#include "Develop/DieGildeAddOn/game/game_data.h"

int gm_ReplaceCardSlot(void*, int);

/* ADDRESS: GOLDDETL 0x00496aa0 */
int gm_ReplaceActivePlayerCardSlot(int slot_index)
{
	return gm_ReplaceCardSlot((gm_CardGameState + 4), slot_index);
}
