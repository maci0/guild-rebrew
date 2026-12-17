/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef Card_1007ce0 Card;
/* SIZE 0x10 */

extern Card_1007ce0 gm_CardGameSlots[24];

/* ADDRESS: GOLD 0x004a7650 */
/* ADDRESS: GOLDTL 0x004a7770 */
/* ADDRESS: GOLDDETL 0x00495ac0 */
int gm_FindCardRankGroup(int* h, int requireOwner, int skip, int* out)
{
	int counts[6];
	int k;
	int g;
	int j;
	int c;
	int max;

	for (k = 1; k < 3; k++) {
		max = 0;
		for (g = 0; g < 6; g++) {
			c = 0;
			for (j = 0; j < 4; j++) {
				if (gm_CardGameSlots[g * 4 + j].count == k &&
					(!requireOwner || gm_CardGameSlots[g * 4 + j].owner != 0)) {
					c++;
				}
			}
			if (c > max) {
				max = c;
			}
			counts[g] = c;
		}
	}
	for (g = 0; g < 6; g++) {
		if (g != skip && counts[g] > 1) {
			*out = g;
			return counts[g];
		}
	}
	return 0;
}

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x004a7d40 */
/* ADDRESS: GOLDDETL 0x00496090 */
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
