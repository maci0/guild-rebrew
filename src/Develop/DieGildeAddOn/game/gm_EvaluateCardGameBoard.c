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
	unsigned char* state;
	int level;

	bestColumn = 0;
	for (i = 1; i < 3; i++) {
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
		state = gm_CardGameState;
		level = *(state + 0xb5);
		if (level < 5 && duplicateRows <= 1 && maxRowCount < 2) {
			*(int*) (state + 0x30 + i * 0x34) = 3;
		}
		else if (level == best) {
			*(int*) (state + 0x30 + i * 0x34) = 2;
		}
		else {
			if (*(int*) state < 6 && level - best <= 1) {
				for (c = 0; c < 6; c++) {
					if (gm_CardGameSlots[bestColumn + c * 4].count != i &&
						gm_CardGameSlots[bestColumn + c * 4].owner == 0) {
						break;
					}
				}
				if (c == 6) {
					*(int*) (state + 0x30 + i * 0x34) = 2;
					continue;
				}
			}
			if (level == 5 && maxRowCount < 2) {
				*(int*) (state + 0x30 + i * 0x34) = 0;
			}
			else {
				*(int*) (state + 0x30 + i * 0x34) = 1;
			}
		}
	}
}
