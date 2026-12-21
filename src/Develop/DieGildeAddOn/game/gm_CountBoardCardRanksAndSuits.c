#include "Develop/DieGildeAddOn/game/game_data.h"

void gm_ConvertUnitsToAmount(int amount, unsigned char k);
void cm_RequestTransferCurrencyNoKill(
	int destination_entity_id,
	int source_entity_id,
	unsigned char slot_kind,
	int amount
);
#include "Develop/client_types.h"
typedef Card_1007ce0 Card;

extern Card_1007ce0 gm_CardGameSlots[24];

/* ADDRESS: GOLDTL 0x004a7f90 */
/* ADDRESS: GOLDDETL 0x004962e0 */
/* ADDRESS: GOLDDE 0x004a7e70 */
void gm_CountBoardCardRanksAndSuits(int* h, int* rank_n, int* rank, int* suit_n, int* suit)
{
	int suits[4] = {0};
	int ranks[6] = {0};
	int n;
	int i;

	n = ((unsigned char*) gm_CardGameState)[0xb5];
	for (i = 2; i < n; i++) {
		suits[gm_CardGameSlots[h[i + 2]].suit]++;
		ranks[gm_CardGameSlots[h[i + 2]].rank]++;
	}
	*rank_n = ranks[0];
	*rank = 0;
	for (i = 1; i < 6; i++) {
		if (ranks[i] > *rank_n) {
			*rank_n = ranks[i];
			*rank = i;
		}
	}
	*suit_n = suits[0];
	*suit = 0;
	for (i = 1; i < 4; i++) {
		if (suits[i] > *suit_n) {
			*suit_n = suits[i];
			*suit = i;
		}
	}
}
