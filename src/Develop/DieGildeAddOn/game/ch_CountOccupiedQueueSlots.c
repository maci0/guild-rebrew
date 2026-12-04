#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x00402b80 */
int __cdecl ch_CountOccupiedQueueSlots(void)
{
	CH_QUEUE_SLOT* base;
	int count;
	int i;

	base = (CH_QUEUE_SLOT*) ch_ActionQueuePool;
	count = 0;
	for (i = 0; i < 2000; i++) {
		if ((base++)->belegt != 0) {
			count++;
		}
	}
	return count;
}
