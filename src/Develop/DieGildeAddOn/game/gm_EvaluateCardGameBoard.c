#include "Develop/DieGildeAddOn/game/game_data.h"

void __cdecl gm_ConvertUnitsToAmount(int amount, unsigned char k);
void __cdecl cm_RequestTransferCurrencyNoKill(int a, int b, unsigned char k, int amount);
#include "Develop/client_types.h"
typedef Card_1007ce0 Card;

extern Card_1007ce0 gm_CardGameSlots[24];

/* The 0x180-byte native table is addressed literally; no data row owns it. */
#ifdef REBREW_GOLD
#define CARD_TABLE_8 0x00f83668
#define CARD_TABLE_C 0x00f8366c
#else
#define CARD_TABLE_8 0x01007ce8
#define CARD_TABLE_C 0x01007cec
#endif
/* ADDRESS: GOLDTL 0x004a7be0 */
/* ADDRESS: GOLDDE 0x00495f30 */
void __cdecl gm_EvaluateCardGameBoard(void)
{
	int counts[6];
	int off;
	int duplicateRows;
	int maxRowCount;
	int bestColumn;
	int i;
	int g;
	int j;
	int c;
	int best;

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
			maxRowCount = c > maxRowCount ? c : maxRowCount;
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
		if ((unsigned char) gm_CardGameState[0xb5] < 5 && duplicateRows <= 1 && maxRowCount < 2) {
			*(int*) (gm_CardGameState + 0x30 + off) = 3;
		} else if ((unsigned char) gm_CardGameState[0xb5] == best) {
			*(int*) (gm_CardGameState + 0x30 + off) = 2;
		} else if (*(int*) gm_CardGameState < 6 && (unsigned char) gm_CardGameState[0xb5] - best <= 1) {
			for (c = 0; c < 6; c++) {
				if (((int*) CARD_TABLE_C)[bestColumn * 4 + c * 16 - 1] != i &&
				    ((int*) CARD_TABLE_C)[bestColumn * 4 + c * 16] == 0) {
					break;
				}
			}
			if (c == 6) {
				*(int*) (gm_CardGameState + 0x30 + off) = 2;
			} else if ((unsigned char) gm_CardGameState[0xb5] == 5 && maxRowCount < 2) {
				*(int*) (gm_CardGameState + 0x30 + off) = 0;
			} else {
				*(int*) (gm_CardGameState + 0x30 + off) = 1;
			}
		} else if ((unsigned char) gm_CardGameState[0xb5] == 5 && maxRowCount < 2) {
			*(int*) (gm_CardGameState + 0x30 + off) = 0;
		} else {
			*(int*) (gm_CardGameState + 0x30 + off) = 1;
		}
		off += 0x34;
		i++;
	} while (off < 0x9c);
}
