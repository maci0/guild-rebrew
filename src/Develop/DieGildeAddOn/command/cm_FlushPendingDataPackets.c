#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/command/client_queued_packet.h"


typedef struct pkt99_payload {
	unsigned char b[0x80];
} pkt99_payload;
/* SIZE 0x80 */

typedef COMMAND_STATUS_SLOT cell10;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/command.h"
extern int cm_StagedRawPacketLen;
extern COMMAND_STATUS_SLOT cm_CommandStatusQueue[0x8000];

int __cdecl ahm_GetCommandPayloadSize(unsigned char*);

/* ADDRESS: GOLDTL 0x004c4090 */
/* ADDRESS: GOLDDE 0x004b1aa0 */
int __cdecl cm_FlushPendingDataPackets(void)
{
	CLIENT_QUEUED_PACKET* p;
	CLIENT_QUEUED_PACKET* last;
	struct {
		int daten_offset;
		CLIENT_QUEUED_PACKET* voriges;
		int erste_folge;
	} state;
	int seq;

	if (cm_StagedRawPacketLen == 0)
		return 0;
	if (nt_ConnectionClosed != 0)
		return 0;
	state.voriges = 0;
	state.erste_folge = cm_CommandTick + 1;
	for (state.daten_offset = 0; state.daten_offset < cm_StagedRawPacketLen; state.daten_offset += 0x80) {
		seq = (cm_CommandTick += 1) & 0x7fff;
		p = &cm_ClientPacketPool[seq];
		p->type = 7;
		p->crc = ahm_GetCommandPayloadSize((unsigned char*) p);
#ifdef REBREW_GOLD
		*(pkt99_payload*) p->data = *(pkt99_payload*) (0xa68800 + state.daten_offset);
#elif defined(REBREW_GOLDDE)
		*(pkt99_payload*) p->data = *(pkt99_payload*) (cm_RawPacketPayloadBuf + state.daten_offset);
#else
		*(pkt99_payload*) p->data = *(pkt99_payload*) (0xaece00 + state.daten_offset);
#endif
		p->flag = 0;
		p->seq = seq;
		p->cur = cm_CommandTick;
		p->nextseq = 0;
		if (state.voriges != 0)
			state.voriges->nextseq = cm_CommandTick;
		state.voriges = p;
		cm_CommandStatusQueue[seq].f0 = 0;
		cm_CommandStatusQueue[seq].f2 = seq;
		last = (*(CLIENT_QUEUED_PACKET**) &cm_CommandQueueCount);
		if (last != 0) {
			while (last->next != 0)
				last = last->next;
			p->prev = last;
			last->next = p;
		} else {
			(*(CLIENT_QUEUED_PACKET**) &cm_CommandQueueCount) = p;
			p->prev = 0;
		}
		p->next = 0;
	}
	cm_StagedRawPacketLen = 0;
	return state.erste_folge;
}
