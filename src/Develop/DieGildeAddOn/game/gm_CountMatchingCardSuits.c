#include "Develop/client_types.h"
extern Card_1007ce0 gm_CardGameSlots[24];
/* ADDRESS: GOLDTL 0x004a7710 */
int gm_CountMatchingCardSuits(int* card_indices, int skip_first_two)
{
	int card_index;
	int reference_suit;
	int matching_count;

	matching_count = 1;
	card_index = skip_first_two ? 2 : 0;
	if (card_indices[card_index] < 0) {
		return 0;
	}
	if (card_indices[card_index + 1] < 0) {
		return 0;
	}
	reference_suit = *(int*) (((int) gm_CardGameSlots + 0x4) + card_indices[card_index] * 16);
	card_index++;
	while (card_index < 5) {
		if (card_indices[card_index] < 0) {
			break;
		}
		if (reference_suit == *(int*) (((int) gm_CardGameSlots + 0x4) + card_indices[card_index] * 16)) {
			matching_count++;
		}
		card_index++;
	}
	return matching_count;
}
