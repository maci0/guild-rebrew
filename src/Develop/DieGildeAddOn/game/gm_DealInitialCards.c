/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef Card_1007ce0 Card;
/* SIZE 0x10 */

extern Card_1007ce0 gm_CardGameSlots[24];

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004a8520 */
/* ADDRESS: GOLDTL 0x004a8640 */
/* ADDRESS: GOLDDETL 0x00496990 */
/* ADDRESS: GOLDDE 0x004a8520 */
void gm_DealInitialCards(void)
{
	int j;
	int p;

	for (j = 0; j < 3; j++) {
		for (p = 0; p < 3; p++) {
			*(int*) (gm_CardGameState + 0xc + j * 4 + p * 0x34) = gm_DrawCard(p);
			if (j > 1) {
				gm_CardGameSlots[*(int*) (gm_CardGameState + 0xc + j * 4 + p * 0x34)].owner = 1;
			}
			else {
				gm_CardGameSlots[*(int*) (gm_CardGameState + 0xc + j * 4 + p * 0x34)].owner = 0;
			}
		}
	}
	gm_CardGameState[0xb5] += 3;
}
