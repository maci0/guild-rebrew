#include "Develop/client_types.h"
typedef Card_1007ce0 Card;
// SIZE 0x10

extern Card_1007ce0 gm_CardGameSlots[24];

/* ADDRESS: GOLDTL 0x004a7340 */
int __cdecl gm_FindCardThreeOfAKind(int* h, int* out, int startAtTwo)
{
	int s;
	int i;
	int k;
	int n;
	int rank;
	int* p;

	s = startAtTwo ? 2 : 0;
	if (h[s] >= 0 && h[s + 1] >= 0 && h[s + 2] >= 0 && s < 3) {
		p = &h[s];
		i = s + 1;
		do {
			rank = gm_CardGameSlots[*p].rank;
			out[0] = *p;
			n = 1;
			for (k = i; k < 5; k++) {
				if (h[k] < 0) {
					return 0;
				}
				if (gm_CardGameSlots[h[k]].rank == rank) {
					out[n++] = h[k];
					if (n == 3) {
						return 1;
					}
				}
			}
			p++;
			i++;
		} while (i < 4);
	}
	return 0;
}
