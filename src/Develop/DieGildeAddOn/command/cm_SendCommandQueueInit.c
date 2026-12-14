#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLDDE 0x004b1980 */
/* ADDRESS: GOLD 0x004c3600 */
void cm_SendCommandQueueInit(void)
{
	char buf[0x9c];

	buf[0] = 3;
	*(int*) (buf + 0x10) = 0xa03ef57c;
	*(int*) (buf + 0x14) = 0;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
