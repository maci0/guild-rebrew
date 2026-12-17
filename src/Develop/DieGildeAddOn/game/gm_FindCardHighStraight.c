typedef struct Card {
	int v;
	int a;
	int b;
	int c;
} Card;
/* SIZE 0x10 */

typedef struct Hand {
	int c[5];
} Hand;
/* SIZE 0x14 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Card_1007ce0 gm_CardGameSlots[24];

int gm_FindCardHighStraight(Hand* in, Hand* out, int disabled)
{
	int swapped;
	int k;
	int j;
	int t;

	swapped = 1;
	if (disabled != 0 || in->c[0] < 0 || in->c[1] < 0 || in->c[2] < 0 || in->c[3] < 0 || in->c[4] < 0) {
		return 0;
	}
	*out = *in;
	for (k = 0; k < 4 && swapped; k++) {
		swapped = 0;
		for (j = k + 1; j < 5; j++) {
			if (((Card*) gm_CardGameSlots)[out->c[j]].v < ((Card*) gm_CardGameSlots)[out->c[k]].v) {
				t = out->c[k];
				out->c[k] = out->c[j];
				swapped = 1;
				out->c[j] = t;
			}
		}
	}
	if (((Card*) gm_CardGameSlots)[out->c[0]].v != 1) {
		return 0;
	}
	for (k = 0; k < 4; k++) {
		if (((Card*) gm_CardGameSlots)[out->c[k + 1]].v <= ((Card*) gm_CardGameSlots)[out->c[k]].v) {
			return 0;
		}
	}
	return 1;
}
