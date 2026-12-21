typedef struct {
	char pad0[0x24];
	int canFullBet;
	char pad28[0xc];
} CardGameSlot;
/* SIZE 0x34 */

typedef struct {
	CardGameSlot slots[3];
	char pad9c[0x8];
	int minBet;
	int maxBet;
	int currentBet;
	int activeSlot;
} CardGameState;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned short gm_RandomMod(short);

/* ADDRESS: GOLD 0x004a86f0 */
/* ADDRESS: GOLDTL 0x004a8810 */
/* ADDRESS: GOLDDETL 0x00496b60 */
/* ADDRESS: GOLDDE 0x004a86f0 */
void gm_PickCardGameBet(void)
{
	if (((CardGameState*) gm_CardGameState)->activeSlot != 0) {
		if (((CardGameState*) gm_CardGameState)->slots[((CardGameState*) gm_CardGameState)->activeSlot].canFullBet !=
			0) {
			((CardGameState*) gm_CardGameState)->currentBet = gm_RandomMod(
																  (short) ((CardGameState*) gm_CardGameState)->maxBet -
																  (short) ((CardGameState*) gm_CardGameState)->minBet
															  ) +
															  ((CardGameState*) gm_CardGameState)->minBet;
		}
		else {
			((CardGameState*) gm_CardGameState)->currentBet =
				gm_RandomMod(
					((((CardGameState*) gm_CardGameState)->maxBet - ((CardGameState*) gm_CardGameState)->minBet) >> 1)
				) +
				((CardGameState*) gm_CardGameState)->minBet;
		}
	}
}
