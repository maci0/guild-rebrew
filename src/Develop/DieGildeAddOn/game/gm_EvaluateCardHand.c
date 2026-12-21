/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

extern Card_1007ce0 gm_CardGameSlots[24];

/* Pattern match of the 32-bit value against the static group tables. */
/* ADDRESS: GOLDTL 0x004a8070 */
/* ADDRESS: GOLDDETL 0x004963c0 */
/* ADDRESS: GOLDDE 0x004a7f50 */
int gm_EvaluateCardHand(int value, int* out1, int* out2, int* out3, int* out4)
{
	int groups2 = 0;
	int groups1 = 0;
	int max1 = 0;
	int max2 = 0;
	int best2 = 0;
	int best = -1;
	int second = -1;
	int mode = 0;
	int next = 0;
	int counts2[4];
	int counts1[6];
	int first;
	int i;
	int n;

	for (first = 0; first < 6; first++) {
		n = 0;
		for (i = 0; i < 4; i++) {
			if (gm_CardGameSlots[first * 4 + i].count == value) {
				n++;
			}
		}
		counts1[first] = n;
		if (n > 1) {
			groups2++;
			if (n > max1) {
				best = next;
				max1 = n;
				next = first;
			}
			else if (best < 0) {
				best = first;
			}
		}
	}
	second = best;
	for (first = 0; first < 4; first++) {
		n = 0;
		for (i = 0; i < 6; i++) {
			if (gm_CardGameSlots[i * 4 + first].count == value) {
				n++;
			}
		}
		counts2[first] = n;
		if (n > 1) {
			groups1++;
		}
		if (n > max2) {
			max2 = n;
			best2 = first;
		}
	}
	if (groups1 == 1 && max2 == 5) {
		mode = 6;
		*out3 = best2;
	}
	if (groups2 == 0) {
		if (counts1[0] != 0 && counts1[5] != 0) {
			if (mode == 6) {
				return mode;
			}
		}
		else {
			return (mode == 6) ? 8 : 4;
		}
	}
	else if (groups2 == 1 && max1 == 4) {
		*out1 = next;
		return 7;
	}
	else if (groups2 == 2 && max1 == 3) {
		*out1 = next;
		*out2 = second;
		return 5;
	}
	else if (groups2 == 1 && max1 == 3) {
		*out1 = next;
		return 3;
	}
	else if (groups2 == 2 && max1 == 2) {
		*out1 = next;
		*out2 = second;
		for (i = 3; i >= 0; i--) {
			if (gm_CardGameSlots[next * 4 + i].count == value) {
				*out3 = i;
			}
			if (gm_CardGameSlots[second * 4 + i].count == value) {
				*out4 = i;
			}
		}
		return 2;
	}
	else if (groups2 == 1 && max1 == 2) {
		*out1 = next;
		for (i = 3; i >= 0; i--) {
			if (gm_CardGameSlots[next * 4 + i].count == value) {
				*out3 = i;
				return 1;
			}
		}
		return 1;
	}
	return 0;
}
