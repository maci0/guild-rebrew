#include "Develop/DieGildeAddOn/game/game_data.h"

int gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x004a7d40 */
/* ADDRESS: GOLDDE 0x00496090 */
void ai_EvaluateCardGameFold(void)
{
	int off;
	char* p;
	char* q;
	int rank_n;
	int row;
	int suit_rank;
	int rank;
	char suit[4];
	char suit_n[4];
	int i;
	int j;
	int n;
	row = 1;
	off = 0x34;
	do {
		n = *(int*) (off + gm_CardGameState + 0x30);
		p = off + gm_CardGameState + 4;
		if (n == 0 && *(int*) (p + 0x1c) == 0 && *(unsigned char*) (gm_CardGameState + 0xb5) >= 4) {
			*(int*) (p + 0x24) = *(int*) gm_CardGameState;
		}
		i = 0;
		j = 0;
		do {
			if (i != row && (q = j + gm_CardGameState + 4, *(int*) (q + 0x28) < 0)) {
				gm_CountBoardCardRanksAndSuits((int*) q, &rank_n, &rank, (int*) suit_n, (int*) suit);
				switch (*(int*) (p + 0x28)) {
				case 0:
					if (*(int*) (p + 0x1c) != 0) {
						if (rank_n > 2) {
							*(int*) (p + 0x24) = *(int*) gm_CardGameState;
						}
					}
					else if (rank_n > 1 || (unsigned short) gm_RandomMod(4) == 1) {
						*(int*) (p + 0x24) = *(int*) gm_CardGameState;
					}
					break;
				case 1:
					if (*(int*) (p + 0x1c) != 0) {
						int suit_rank2;
						if (gm_FindCardRankGroup((int*) (p + 4), 0, 7, &suit_rank2) < rank_n &&
							*(int*) gm_CardGameState >= 6 && *(unsigned char*) (gm_CardGameState + 0xb5) >= 5) {
							*(int*) (p + 0x24) = *(int*) gm_CardGameState;
						}
					}
					else {
						n = gm_FindCardRankGroup((int*) (p + 4), 0, 7, &suit_rank);
						if (*(int*) gm_CardGameState >= 6 && n <= rank_n && (n < rank_n || suit_rank < rank)) {
							*(int*) (p + 0x24) = *(int*) gm_CardGameState;
						}
					}
					break;
				case 2: {
					int suit_rank2;
					if (*(int*) (p + 0x1c) == 0 &&
						(n = gm_FindCardRankGroup((int*) (p + 4), 0, 7, &suit_rank2),
						 *(unsigned char*) (gm_CardGameState + 0xb5) < 5) &&
						n == 3 && (unsigned short) gm_RandomMod(4) == 1) {
						*(int*) (p + 0x24) = *(int*) gm_CardGameState;
					}
					break;
				}
				case 3: {
					int suit_rank2;
					if (*(int*) (p + 0x1c) == 0 &&
						(n = gm_FindCardRankGroup((int*) (p + 4), 0, 7, &suit_rank2),
						 *(unsigned char*) (gm_CardGameState + 0xb5) < 5) &&
						n == 3 && (unsigned short) gm_RandomMod(5) == 1) {
						*(int*) (p + 0x24) = *(int*) gm_CardGameState;
					}
					break;
				}
				}
				goto next_opponent;
			next_opponent:;
			}
			j += 0x34;
			i++;
		} while (j < 0x68);
		off += 0x34;
		row++;
	} while (off < 0x9c);
}
