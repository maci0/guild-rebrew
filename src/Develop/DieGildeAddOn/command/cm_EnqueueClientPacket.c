#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_status_queue.h"

#include "Develop/DieGildeAddOn/command/client_queued_packet.h"


#ifndef REBREW_SERVERDE
#include "Develop/Units/net/net.h"
#else
extern int cm_LastSyncCount;
#endif

extern int nt_ConnectionClosed;
extern unsigned char* nt_SendBuffer;
extern int cm_StagedRawPacketLen;
int cm_FlushPendingDataPackets(void);
int ahm_GetCommandPayloadSize(unsigned char*);

CLIENT_QUEUED_PACKET cm_ClientPacketPool[0x8000];
COMMAND_STATUS_SLOT cm_CommandStatusQueue[0x8000];
unsigned int cm_CommandTick;
CLIENT_QUEUED_PACKET* cm_CommandQueueCount;

/* ADDRESS: GOLDTL 0x004c4330 */
/* ADDRESS: GOLDDE 0x004b1d40 */
int cm_EnqueueClientPacket(CLIENT_QUEUED_PACKET* queuedInput)
{
	CLIENT_QUEUED_PACKET* p;
	CLIENT_QUEUED_PACKET* q;
	CLIENT_QUEUED_PACKET* last;
	int n;
	int seq;

	if (nt_ConnectionClosed != 0)
		return -1;
	n = cm_CommandTick + 1;
	seq = n & 0x7fff;
	p = &cm_ClientPacketPool[seq];
	if (nt_ClientSocket != -1 && (*(CLIENT_QUEUED_PACKET**)&nt_SendBuffer) == p)
		return -1;
	for (q = cm_CommandQueueCount; q != 0; q = q->next) {
		if (q == p)
			return -1;
	}
	cm_CommandTick = n;
	*p = *queuedInput;
	p->crc = ahm_GetCommandPayloadSize((unsigned char*)p);
	p->flag = 0;
	p->seq = seq;
	p->cur = cm_CommandTick;
	p->nextseq = 0;
	if (queuedInput->type == 0x20 && queuedInput->data[0] == 0xe)
		cm_LastSyncCount = p->cur;
	cm_CommandStatusQueue[seq].f0 = 0;
	cm_CommandStatusQueue[seq].f2 = seq;
	last = cm_CommandQueueCount;
	if (last != 0) {
		while (last->next != 0)
			last = last->next;
		p->prev = last;
		last->next = p;
	} else {
		cm_CommandQueueCount = p;
		p->prev = 0;
	}
	p->next = 0;
	if (cm_StagedRawPacketLen != 0)
		p->nextseq = cm_FlushPendingDataPackets();
	return seq;
}
