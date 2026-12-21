#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLD 0x004c5870 */
/* ADDRESS: GOLDTL 0x004c6330 */
/* ADDRESS: GOLDDETL 0x004b3bf0 */
/* ADDRESS: GOLDDE 0x004c5870 */
void cm_RequestUpdateResidenceDecor(int entityId)
{
	char buf[0x9c];

	buf[0] = 0x43;
	*(int*) (buf + 0x10) = entityId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
