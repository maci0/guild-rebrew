#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


/* ADDRESS: GOLDTL 0x004079d0 */
/* ADDRESS: GOLDDE 0x00406b70 */
void __cdecl ch_ExecFinishAnimation(struct CH_ACTION* task)
{
    if (ch_FinishAnimation((char*) task) == -1)
        ch_RemoveQueueEntry((char*) task);
}
