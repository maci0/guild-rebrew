#include "Develop/DieGildeAddOn/game/ch_queue.h"

int ch_FinishAnimation(char* task);

/* ADDRESS: GOLDTL 0x004079d0 */
/* ADDRESS: GOLDDE 0x00406b70 */
void ch_ExecFinishAnimation(struct CH_ACTION* task)
{
    if (ch_FinishAnimation((char*) task) == -1)
        ch_RemoveQueueEntry((char*) task);
}
