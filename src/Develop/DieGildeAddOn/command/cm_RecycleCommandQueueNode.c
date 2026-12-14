#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

extern char* cm_CommandQueueFreeHead;
extern char* cm_CommandQueueHead;

/* ADDRESS: GOLD 0x004c4130 */
/* ADDRESS: GOLDTL 0x004c4aa0 */
/* ADDRESS: GOLDDE 0x004b24b0 */
void cm_RecycleCommandQueueNode(char* node)
{
	CLIENT_QUEUED_PACKET* pkt;
	CLIENT_QUEUED_PACKET* prev;
	CLIENT_QUEUED_PACKET* next;

	pkt = (CLIENT_QUEUED_PACKET*) node;
	prev = pkt->prev;
	if (prev != 0) {
		prev->next = pkt->next;
	}
	else {
		cm_CommandQueueHead = (char*) pkt->next;
	}
	next = pkt->next;
	if (next != 0) {
		next->prev = pkt->prev;
	}
	pkt->prev = 0;
	pkt->next = (CLIENT_QUEUED_PACKET*) cm_CommandQueueFreeHead;
	cm_CommandQueueFreeHead = node;
}
