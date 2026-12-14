#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c4920 */
/* ADDRESS: GOLDTL 0x004c5290 */
/* ADDRESS: GOLDDE 0x004b2ca0 */
void cm_RequestMoveObjekt(int srcObjId, int dstObjId, int count)
{
	char buf[0x9c];
	CLIENT_QUEUED_PACKET* pkt;

	pkt = (CLIENT_QUEUED_PACKET*) buf;
	pkt->type = cmdt_MOVE_OBJEKT;
	*(int*) pkt->data = srcObjId;
	*(int*) (pkt->data + 4) = dstObjId;
	*(int*) (pkt->data + 8) = count;
	cm_EnqueueClientPacket(pkt);
}
