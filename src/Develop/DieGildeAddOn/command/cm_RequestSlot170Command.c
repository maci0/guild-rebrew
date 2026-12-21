#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
/* ADDRESS: GOLD 0x004c6230 */
/* ADDRESS: GOLDTL 0x004c6db0 */
/* ADDRESS: GOLDDETL 0x004b45b0 */
/* ADDRESS: GOLDDE 0x004c6230 */
void cm_RequestSlot170Command(int* values)
{
	char buf[0x9c];

	buf[0] = 0x66;
	*(int*) (buf + 0x10) = values[0];
	*(int*) (buf + 0x14) = values[1];
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
