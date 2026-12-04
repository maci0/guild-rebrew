#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
















typedef struct pkt99_payload {
	unsigned char b[0x80];
} pkt99_payload;
/* SIZE 0x80 */

typedef COMMAND_STATUS_SLOT cell10;

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_aed330;
extern CLIENT_QUEUED_PACKET g_aed740[0x8000];
extern COMMAND_STATUS_SLOT cm_CommandStatusQueue[0x8000];
extern unsigned char cm_RawPacketPayloadBuf[1024];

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

	if (g_aed330 == 0)
		return 0;
	if (nt_ConnectionClosed != 0)
		return 0;
	state.voriges = 0;
	state.erste_folge = g_1005768 + 1;
	for (state.daten_offset = 0; state.daten_offset < g_aed330; state.daten_offset += 0x80) {
		seq = (g_1005768 += 1) & 0x7fff;
		p = &g_aed740[seq];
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
		p->cur = g_1005768;
		p->nextseq = 0;
		if (state.voriges != 0)
			state.voriges->nextseq = g_1005768;
		state.voriges = p;
		cm_CommandStatusQueue[seq].f0 = 0;
		cm_CommandStatusQueue[seq].f2 = seq;
		last = (*(CLIENT_QUEUED_PACKET**) &g_1005760);
		if (last != 0) {
			while (last->next != 0)
				last = last->next;
			p->prev = last;
			last->next = p;
		} else {
			(*(CLIENT_QUEUED_PACKET**) &g_1005760) = p;
			p->prev = 0;
		}
		p->next = 0;
	}
	g_aed330 = 0;
	return state.erste_folge;
}
