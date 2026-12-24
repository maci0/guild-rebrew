/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef DISPLAY_COUNTER Pair0c;
/* SIZE 0xc */

/* ADDRESS: GOLDTL 0x00473690 */
/* ADDRESS: GOLDDETL 0x004663e0 */
/* ADDRESS: GOLDDE 0x00476b90 */
void d2_AddDisplayCounter(int key, int amt)
{
	int i;
	int a;

	if (amt == 0) {
		return;
	}
	for (i = 0, a = (int) d2_DisplayCounters; a < (int) (d2_DisplayCounters + 6); a += 0xc, i++) {
		if (*(int*) a == key) {
			break;
		}
	}
	if (i == 6) {
		for (i = 0, a = (int) d2_DisplayCounters; a < (int) (d2_DisplayCounters + 6); a += 0xc, i++) {
			if (*(int*) a == -1) {
				break;
			}
		}
		if (i == 6) {
			return;
		}
	}
	d2_DisplayCounters[i].key = key;
	d2_DisplayCounters[i].val += amt;
}
