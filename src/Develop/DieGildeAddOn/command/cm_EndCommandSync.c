#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

unsigned int cm_CommandSyncEnd;

/* ADDRESS: GOLD 0x004c3b40 */
/* ADDRESS: GOLDTL 0x004c44b0 */
/* ADDRESS: GOLDDETL 0x004b1ec0 */
/* ADDRESS: GOLDDE 0x004c3b40 */
void cm_EndCommandSync(void)
{
	cm_CommandSyncEnd = cm_CommandTick + 1;
}
