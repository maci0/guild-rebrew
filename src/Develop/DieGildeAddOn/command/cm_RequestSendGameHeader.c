#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLDDE 0x004b2850 */
void cm_RequestSendGameHeader(int totalBytes)
{
	char buf[0x9c];

	buf[0] = 8;
	*(int*) (buf + 0x10) = totalBytes;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
