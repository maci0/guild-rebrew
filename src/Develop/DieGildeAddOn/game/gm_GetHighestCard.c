/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef Card_1007ce0 Card;
/* SIZE 0x10 */

extern Card_1007ce0 gm_CardGameSlots[24];

/* ADDRESS: GOLD 0x004a76d0 */
/* ADDRESS: GOLDTL 0x004a77f0 */
/* ADDRESS: GOLDDETL 0x00495b40 */
/* ADDRESS: GOLDDE 0x004a76d0 */
int gm_GetHighestCard(int* hand, int skipFirstTwo)
{
	int start;
	int best;
	int i;
	int rank;
	int suit;

	start = skipFirstTwo ? 2 : 0;
	best = hand[start];
	if (best < 0) {
		return -1;
	}
	i = start + 1;
	if (hand[i] < 0) {
		return best;
	}
	rank = gm_CardGameSlots[best].rank;
	suit = gm_CardGameSlots[best].suit;
	for (; i < 5; i++) {
		if (hand[i] < 0) {
			break;
		}
		if (gm_CardGameSlots[hand[i]].rank > rank) {
			best = hand[i];
			rank = gm_CardGameSlots[best].rank;
			suit = gm_CardGameSlots[best].suit;
		}
		else if (gm_CardGameSlots[hand[i]].rank == rank && gm_CardGameSlots[hand[i]].suit > suit) {
			best = hand[i];
			suit = gm_CardGameSlots[best].suit;
		}
	}
	return best;
}
