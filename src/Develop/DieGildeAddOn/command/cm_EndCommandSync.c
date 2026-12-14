#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

unsigned int cm_CommandSyncEnd;

#if defined(REBREW_GOLD) || defined(REBREW_SERVERDE)
/* ADDRESS: GOLD 0x004c3b40 */
void cm_EndCommandSync(void)
{
	cm_CommandSyncEnd = cm_CommandTick + 1;
}
#else
/* ADDRESS: GOLDTL 0x004c44b0 */
/* ADDRESS: GOLDDE 0x004b1ec0 */
void cm_EndCommandSync(void)
{
	cm_CommandSyncEnd = cm_CommandTick + 1;
}
#endif
