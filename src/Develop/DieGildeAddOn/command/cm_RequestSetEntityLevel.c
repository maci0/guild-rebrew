#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLD 0x004c59b0 */
/* ADDRESS: GOLDTL 0x004c6470 */
/* ADDRESS: GOLDDE 0x004b3d30 */
void cm_RequestSetEntityLevel(int entityId, char level)
{
	char buf[0x9c];

	buf[0] = 0x48;
	*(int*) (buf + 0x10) = entityId;
	buf[0x14] = level;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
