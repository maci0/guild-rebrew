#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

extern Card_1007ce0 gm_CardGameSlots[24];

/* ADDRESS: GOLDTL 0x004a70c0 */
int gm_GetCardInHand(int player_idx, int card_slot, Card_1007ce0* out)
{
	int idx;

	if (player_idx <= 2 && card_slot <= 4) {
		idx = *(int*) (*(int*) &gm_CardGameState + (player_idx * 13 + card_slot) * 4 + 0xc);
		if (idx != -1) {
			*out = gm_CardGameSlots[idx];
			return 1;
		}
	}
	return 0;
}
