#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c4e00 */
/* ADDRESS: GOLDTL 0x004c57e0 */
/* ADDRESS: GOLDDETL 0x004b3180 */
/* ADDRESS: GOLDDE 0x004c4e00 */
void cm_RequestKillSpieler(int entityId, int flag)
{
	char buf[0x9c];

	buf[0] = cmdt_KILL_SPIELER;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = flag;
	cm_EnqueueClientPacket(buf);
}
