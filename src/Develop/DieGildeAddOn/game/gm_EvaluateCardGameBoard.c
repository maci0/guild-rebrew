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

/* The 0x180-byte native table is addressed literally; no data row owns it. */
#ifdef REBREW_GOLD
#define CARD_TABLE_8 ((int) gm_CardGameSlots + 0x8)
#define CARD_TABLE_C ((int) gm_CardGameSlots + 0xc)
#else
#define CARD_TABLE_8 ((int) gm_CardGameSlots + 0x8)
#define CARD_TABLE_C ((int) gm_CardGameSlots + 0xc)
#endif
/* ADDRESS: GOLDTL 0x004a7be0 */
/* ADDRESS: GOLDDETL 0x00495f30 */
/* ADDRESS: GOLDDE 0x004a7ac0 */
void gm_EvaluateCardGameBoard(void)
{
	int counts[6];
	int bestColumn;
	int maxRowCount;
	int duplicateRows;
	int off;
	int best;
	int i;
	int g;
	int j;
	int c;
	unsigned char* state = 0;
	int stateByte;
	int value;

	bestColumn = 0;
	i = 1;
	off = 0x34;
	do {
		duplicateRows = 0;
		maxRowCount = 0;
		best = 0;
		for (g = 0; g < 6; g++) {
			c = 0;
			for (j = 0; j < 4; j++) {
				if (((int*) CARD_TABLE_8)[(g * 4 + j) * 4] == i) {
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
				if (((int*) CARD_TABLE_8)[g * 4 + j * 16] == i) {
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
		stateByte = *(unsigned char*) (state + 0xb5);
		value = 2;
		if (stateByte >= 5 || maxRowCount >= 2 || duplicateRows > 1) {
			if (best == stateByte) {
				*(int*) (state + 0x30 + off) = 3;
			}
			else if (stateByte == best) {
				*(int*) (state + 0x30 + off) = value;
			}
			else {
				if (*(int*) state < 6 && stateByte - best <= 1) {
					for (c = 0; c < 6; c++) {
						if (((int*) CARD_TABLE_C)[bestColumn * 4 + c * 16 - 1] != i &&
							((int*) CARD_TABLE_C)[bestColumn * 4 + c * 16] == 0) {
							break;
						}
					}
					if (c == 6) {
						*(int*) (state + 0x30 + off) = value;
					}
					else if (stateByte == 5 && maxRowCount < value) {
						*(int*) (state + 0x30 + off) = 0;
					}
					else {
						*(int*) (state + 0x30 + off) = 1;
					}
				}
				else if (stateByte == 5 && maxRowCount < value) {
					*(int*) (state + 0x30 + off) = 0;
				}
				else {
					*(int*) (state + 0x30 + off) = 1;
				}
			}
		}
		else {
			*(int*) (state + 0x30 + off) = 3;
		}
		off += 0x34;
		i++;
	} while (off < 0x9c);
}
