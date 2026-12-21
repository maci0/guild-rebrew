/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */

void he_ApplyZigeunerFavorPenalty(int, int);
void he_ApplyZigeunerBetrothal(int, int);
void he_SendZigeunerMsg9e(int, int);

/* ADDRESS: GOLDDETL 0x00561d00 */
/* ADDRESS: GOLDDE 0x005736d0 */
void he_DispatchZigeunerEvent(int actor, int target, int kind)
{
	if (kind == 0) {
		he_ShowZigeunerMessage(actor, target);
	}
	else if (kind == 1) {
		he_ApplyZigeunerFavorPenalty(actor, target);
	}
	else if (kind == 2) {
		he_ApplyZigeunerBetrothal(actor, target);
	}
	else if (kind == 3) {
		he_SwapZigeunerMoods(actor, target);
	}
	else if (kind == 4) {
		he_SendZigeunerMsg9e(actor, target);
	}
	else {
		he_SendZigeunerMsg9f(actor, target);
	}
}
