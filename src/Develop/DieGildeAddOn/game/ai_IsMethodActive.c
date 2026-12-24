/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int ai_ActiveMethodStack[];

/* ADDRESS: GOLD 0x00495790 */
/* ADDRESS: GOLDTL 0x00495150 */
/* ADDRESS: GOLDDETL 0x00483c10 */
/* ADDRESS: GOLDDE 0x004957a0 */
int ai_IsMethodActive(int value)
{
	int i;
	int n;

	n = ai_ActiveMethodCount;
	for (i = 0; i < n; i++) {
		if (ai_ActiveMethodStack[i] == value) {
			return 1;
		}
	}
	return 0;
}
