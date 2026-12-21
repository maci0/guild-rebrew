extern volatile int gm_GameTicks;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0040ac80 */
/* ADDRESS: GOLDDE 0x0040af50 */
void ch_UpdateWait(char* entry)
{
	if (*(int*) (entry + 0xc) == 0) {
		*(int*) (entry + 0x34) = *(int*) ((char*) &gm_GameTicks);
	}
	if (*(unsigned int*) ((char*) &gm_GameTicks) > (unsigned int) (*(int*) (entry + 0x34) + *(int*) (entry + 0x30)) ||
		*(unsigned char*) (entry + 0x190) != 0) {
		ch_RemoveQueueEntry(entry);
	}
}
