#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c5800 */
/* ADDRESS: GOLDTL 0x004c62c0 */
/* ADDRESS: GOLDDE 0x004b3b80 */
void cm_RequestUpdateEconomyStats(void* src)
{
	char buf[0x9c];

	buf[0] = 0x41;
	memcpy(buf + 0x10, src, 0x3a);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
