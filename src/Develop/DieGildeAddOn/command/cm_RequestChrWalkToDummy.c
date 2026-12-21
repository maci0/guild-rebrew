#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c5150 */
/* ADDRESS: GOLDTL 0x004c5ba0 */
/* ADDRESS: GOLDDETL 0x004b34d0 */
/* ADDRESS: GOLDDE 0x004c5150 */
void cm_RequestChrWalkToDummy(int charId, int gebId, int objId, char* text)
{
	char buf[0x9c];
	CLIENT_QUEUED_PACKET* pkt;

	pkt = (CLIENT_QUEUED_PACKET*) buf;
	pkt->type = 0x2f;
	*(int*) pkt->data = charId;
	*(int*) (pkt->data + 4) = gebId;
	*(int*) (pkt->data + 8) = objId;
	strcpy((char*) pkt->data + 0xc, text);
	cm_EnqueueClientPacket(pkt);
}
