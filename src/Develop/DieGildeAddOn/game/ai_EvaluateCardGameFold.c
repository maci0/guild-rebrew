#include "Develop/DieGildeAddOn/game/game_data.h"

int __cdecl gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x004a7d40 */
/* ADDRESS: GOLDDE 0x00496090 */
void __cdecl ai_EvaluateCardGameFold(void)
{
	char* p;
	char* q;
	int rank_n;
	int row;
	int off;
	int suit_rank;
	int rank;
	char suit_n[4];
	char suit[4];
	int i;
	int j;
	int n;
	int unused_rank;
	off = 0x34;
	row = 1;
	do {
		p = gm_CardGameState + off + 4;
		if (*(int*) (p + 0x2c) == 0
		    && *(int*) (p + 0x20) == 0
		    && *(unsigned char*) (gm_CardGameState + 0xb5) >= 4) {
			*(int*) (p + 0x28) = *(int*) gm_CardGameState;
		}
		i = 0;
		j = 0;
		do {
			q = gm_CardGameState + j;
			if (i != row && *(int*) (q + 0x2c) < 0) {
				gm_CountBoardCardRanksAndSuits((int*) (q + 4), &rank_n, &rank, (int*) suit_n, (int*) suit);
				switch (*(int*) (p + 0x2c)) {
				case 0:
					if (*(int*) (p + 0x20) != 0) {
						if (rank_n > 2) {
							goto set_g;
						}
					} else if (rank_n > 1 || (unsigned short) gm_RandomMod(4) == 1) {
						goto set_g;
					}
					break;
				case 1:
					if (*(int*) (p + 0x20) != 0) {
						if (gm_FindCardRankGroup((int*) (p + 8), 0, 7, &unused_rank) < rank_n
						    && *(int*) gm_CardGameState >= 6
						    && *(unsigned char*) (gm_CardGameState + 0xb5) >= 5) {
							goto set_g;
						}
					} else {
						n = gm_FindCardRankGroup((int*) (p + 8), 0, 7, &suit_rank);
						if (*(int*) gm_CardGameState >= 6 && n <= rank_n && (n < rank_n || suit_rank < rank)) {
							goto set_g;
						}
					}
					break;
				case 2:
					if (*(int*) (p + 0x20) == 0
					    && (n = gm_FindCardRankGroup((int*) (p + 8), 0, 7, &unused_rank), *(unsigned char*) (gm_CardGameState + 0xb5) < 5)
					    && n == 3
					    && (unsigned short) gm_RandomMod(4) == 1) {
						goto set_g;
					}
					break;
				case 3:
					if (*(int*) (p + 0x20) == 0
					    && (n = gm_FindCardRankGroup((int*) (p + 8), 0, 7, &unused_rank), *(unsigned char*) (gm_CardGameState + 0xb5) < 5)
					    && n == 3
					    && (unsigned short) gm_RandomMod(5) == 1) {
						goto set_g;
					}
					break;
				}
				goto next_opponent;
set_g:
				*(int*) (p + 0x28) = *(int*) gm_CardGameState;
next_opponent:;
			}
			j += 0x34;
			i++;
		} while (j < 0x68);
		off += 0x34;
		row++;
	} while (off < 0x9c);
}
