/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004a9150 */
/* ADDRESS: GOLDDETL 0x00497490 */
/* ADDRESS: GOLDDE 0x004a9030 */
int ai_CheckAction02bPredicate(int a, char* e, int b, char* out)
{
	int n;
	int h;

	if (*(int*) (e + 0x194) < 2) {
		return 0;
	}
	n = gm_CountStraftatenForEntity(*(int*) (e + 4));
	if (n <= 0) {
		return 0;
	}
	h = *(int*) (e + 0x194) / 2;
	if (h >= n) {
		h = n;
	}
	*(int*) (out + 0x10) = h;
	return 1;
}
