/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

typedef char slot_size_must_be_404[(sizeof(CH_QUEUE_SLOT) == 0x194) ? 1 : -1];

/* ADDRESS: GOLDTL 0x0051fd30 */
/* ADDRESS: GOLDDETL 0x00509000 */
/* ADDRESS: GOLDDE 0x0051ad60 */
CH_QUEUE_SLOT* ch_GetQueueEntryByIndex(int index)
{
	if (index == -1) {
		return 0;
	}
	return &((CH_QUEUE_SLOT*) ch_ActionQueuePool)[index];
}
