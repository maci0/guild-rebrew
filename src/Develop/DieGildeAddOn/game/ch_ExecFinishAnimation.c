/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00406e40 */
/* ADDRESS: GOLDTL 0x004079d0 */
/* ADDRESS: GOLDDETL 0x00406b70 */
/* ADDRESS: GOLDDE 0x00406e40 */
void ch_ExecFinishAnimation(struct CH_ACTION* task)
{
	if (ch_FinishAnimation((char*) task) == -1) {
		ch_RemoveQueueEntry((char*) task);
	}
}
