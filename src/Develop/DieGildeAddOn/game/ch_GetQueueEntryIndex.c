/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0051fd00 */
/* ADDRESS: GOLDDETL 0x00508fd0 */
/* ADDRESS: GOLDDE 0x0051ad30 */
unsigned int ch_GetQueueEntryIndex(unsigned int action)
{
	unsigned int idx;

	if (action != 0) {
		idx = (action - (unsigned int) ch_ActionQueuePool) / 0x194u;
	}
	else {
		idx = 0xffffffffu;
	}
	return idx;
}
