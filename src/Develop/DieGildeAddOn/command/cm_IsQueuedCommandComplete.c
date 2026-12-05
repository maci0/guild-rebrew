#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

extern char* cm_CommandQueueHead;

/* ADDRESS: GOLDDE 0x004b1bd0 */
int cm_IsQueuedCommandComplete(CLIENT_QUEUED_PACKET* n)
{
	CLIENT_QUEUED_PACKET* p;
	CLIENT_QUEUED_PACKET* q;
	int len;
	int off;

	if (n->type == 7 || n->nextseq == 0)
		return 1;
	for (p = ((CLIENT_QUEUED_PACKET*)cm_CommandQueueHead); p != 0; p = p->next) {
		if (p->flag == n->flag && p->cur == n->nextseq)
			break;
	}
	if (p == 0)
		return 0;
	len = *(unsigned short*)p->data;
	q = p;
	for (off = 0x7e; off < len; off += 0x80) {
		for (p = ((CLIENT_QUEUED_PACKET*)cm_CommandQueueHead); p != 0; p = p->next) {
			if (p->flag == q->flag && p->cur == q->nextseq)
				break;
		}
		if (p == 0)
			return 0;
		q = p;
	}
	return 1;
}
