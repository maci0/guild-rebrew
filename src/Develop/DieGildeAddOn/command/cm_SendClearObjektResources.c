#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
/* ADDRESS: GOLD 0x004c6320 */
/* ADDRESS: GOLDTL 0x004c6ea0 */
/* ADDRESS: GOLDDE 0x004b46a0 */
void cm_SendClearObjektResources(char* source)
{
	char buf[0x9c];

	buf[0] = 0x69;
	*(int*) (buf + 0x10) = *(int*) (source + 2);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
