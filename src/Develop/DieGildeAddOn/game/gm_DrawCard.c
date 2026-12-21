/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef Card_1007ce0 Card;
/* SIZE 0x10 */

extern Card_1007ce0 gm_CardGameSlots[24];

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLD 0x004a7760 */
/* ADDRESS: GOLDTL 0x004a7880 */
/* ADDRESS: GOLDDETL 0x00495bd0 */
/* ADDRESS: GOLDDE 0x004a7760 */
int gm_DrawCard(int owner)
{
	int i;

	if (!gm_CardGameState[0xb4]) {
		return -1;
	}
	if ((unsigned char) gm_CardGameState[0xb4] > 10) {
		do {
			i = gm_RandomMod(0x18);
		} while (gm_CardGameSlots[i].count != 3);
	}
	else {
		for (i = 0; i < 24; i++) {
			if (gm_CardGameSlots[i].count == 3) {
				break;
			}
		}
	}
	gm_CardGameSlots[i].count = owner;
	gm_CardGameState[0xb4]--;
	return i;
}
