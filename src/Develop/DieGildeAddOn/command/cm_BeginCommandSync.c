#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

unsigned int cm_CommandSyncStart;

/* ADDRESS: GOLD 0x004c3b30 */
/* ADDRESS: GOLDTL 0x004c44a0 */
/* ADDRESS: GOLDDETL 0x004b1eb0 */
/* ADDRESS: GOLDDE 0x004c3b30 */
void cm_BeginCommandSync(void)
{
	cm_CommandSyncStart = cm_CommandTick + 1;
}
