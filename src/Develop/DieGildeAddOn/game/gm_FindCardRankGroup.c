#include "Develop/client_types.h"
typedef Card_1007ce0 Card;
// SIZE 0x10

extern Card_1007ce0 gm_CardGameSlots[24];

/* ADDRESS: GOLD 0x004a7650 */
/* ADDRESS: GOLDTL 0x004a7770 */
/* ADDRESS: GOLDDE 0x00495ac0 */
int __cdecl gm_FindCardRankGroup(int* h, int requireOwner, int skip, int* out)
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
				if (gm_CardGameSlots[g * 4 + j].count == k && (!requireOwner || gm_CardGameSlots[g * 4 + j].owner != 0)) {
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
