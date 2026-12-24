#include "Develop/DieGildeAddOn/game/game_data.h"

void gm_ConvertUnitsToAmount(int amount, unsigned char k);
void cm_RequestTransferCurrencyNoKill(
	int destination_entity_id,
	int source_entity_id,
	unsigned char slot_kind,
	int amount
);
#include "Develop/client_types.h"
extern Card_1007ce0 gm_CardGameSlots[24];
typedef Card_1007ce0 Card;

typedef struct {
	int round;
	char pad4[0x2c];
	int action;
} CardGameHand;
/* SIZE 0x34 */

typedef struct {
	CardGameHand hands[3];
	char pad9c[0x19];
	unsigned char level;
} CardGameState;

/* ADDRESS: GOLDTL 0x004a7be0 */
/* ADDRESS: GOLDDETL 0x00495f30 */
/* ADDRESS: GOLDDE 0x004a7ac0 */
void gm_EvaluateCardGameBoard(void)
{
	int counts[6];
	int bestColumn;
	int maxRowCount;
	int duplicateRows;
	int best;
	int i;
	int g;
	int j;
	int c;
	CardGameHand* hand;

	bestColumn = 0;
	for (i = 1; i < 3; i++) {
		hand = &((CardGameState*) gm_CardGameState)->hands[i];
		duplicateRows = 0;
		maxRowCount = 0;
		best = 0;
		for (g = 0; g < 6; g++) {
			c = 0;
			for (j = 0; j < 4; j++) {
				if (gm_CardGameSlots[g * 4 + j].count == i) {
					c++;
				}
			}
			if (c > 1) {
				duplicateRows++;
			}
			if (c > maxRowCount) {
				maxRowCount = c;
			}
			counts[g] = c;
		}
		for (g = 0; g < 4; g++) {
			c = 0;
			for (j = 0; j < 6; j++) {
				if (gm_CardGameSlots[g + j * 4].count == i) {
					c++;
				}
			}
			if (c > best) {
				best = c;
				bestColumn = g;
			}
			counts[g] = c;
		}
		if (((CardGameState*) gm_CardGameState)->level < 5 && duplicateRows <= 1 && maxRowCount < 2) {
			hand->action = 3;
		}
		else if (((CardGameState*) gm_CardGameState)->level == best) {
			hand->action = 2;
		}
		else {
			if (((CardGameState*) gm_CardGameState)->hands[0].round < 6 &&
				((CardGameState*) gm_CardGameState)->level - best <= 1) {
				for (c = 0; c < 6; c++) {
					if (gm_CardGameSlots[bestColumn + c * 4].count != i &&
						gm_CardGameSlots[bestColumn + c * 4].owner == 0) {
						break;
					}
				}
				if (c == 6) {
					hand->action = 2;
					continue;
				}
			}
			if (((CardGameState*) gm_CardGameState)->level == 5 && maxRowCount < 2) {
				hand->action = 0;
			}
			else {
				hand->action = 1;
			}
		}
	}
}
