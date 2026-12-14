#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

#include <string.h>
#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLDTL 0x004c5310 */
void cm_SendAllocObjekt(int a1, unsigned short a2, char* data)
{
	char buf[0x9c];
	CLIENT_QUEUED_PACKET* pkt;

	pkt = (CLIENT_QUEUED_PACKET*) buf;
	pkt->type = cmdt_ALLOC_OBJEKT;
	*(int*) pkt->data = a1;
	*(unsigned short*) (pkt->data + 4) = a2;
	memcpy(pkt->data + 6, data, 0x1f);
	cm_EnqueueClientPacket(pkt);
}
