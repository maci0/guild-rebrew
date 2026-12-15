#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/client_types.h"

typedef struct PKT99_PAYLOAD {
	unsigned char b[0x80];
} PKT99_PAYLOAD;
/* SIZE 0x80 */

extern int cm_StagedRawPacketLen;
extern unsigned char cm_RawPacketPayloadBuf[1024];
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/net.h"

/* ADDRESS: GOLD 0x004c3720 */
/* ADDRESS: GOLDTL 0x004c4090 */
/* ADDRESS: GOLDDE 0x004b1aa0 */
int cm_FlushPendingDataPackets(void)
{
	CLIENT_QUEUED_PACKET* p;
	CLIENT_QUEUED_PACKET* last;
	struct {
		int daten_offset;
		CLIENT_QUEUED_PACKET* voriges;
		int erste_folge;
	} state;
	int seq;

	if (cm_StagedRawPacketLen == 0) {
		return 0;
	}
	if (nt_ConnectionClosed != 0) {
		return 0;
	}
	state.voriges = 0;
	state.erste_folge = cm_CommandTick + 1;
	for (state.daten_offset = 0; state.daten_offset < cm_StagedRawPacketLen; state.daten_offset += 0x80) {
		seq = (cm_CommandTick += 1) & 0x7fff;
		p = &cm_ClientPacketPool[seq];
		p->type = 7;
		p->packet_size = ahm_GetCommandPayloadSize((unsigned char*) p);
		*(PKT99_PAYLOAD*) p->data = *(PKT99_PAYLOAD*) (cm_RawPacketPayloadBuf + state.daten_offset);
		p->sender_connection_slot = 0;
		p->status_slot_index = seq;
		p->command_tick = cm_CommandTick;
		p->next_fragment_tick = 0;
		if (state.voriges != 0) {
			state.voriges->next_fragment_tick = cm_CommandTick;
		}
		state.voriges = p;
		cm_CommandStatusQueue[seq].status = 0;
		cm_CommandStatusQueue[seq].sequence_id = seq;
		last = cm_ClientPacketQueueHead;
		if (last != 0) {
			while (last->next != 0) {
				last = last->next;
			}
			p->prev = last;
			last->next = p;
		}
		else {
			cm_ClientPacketQueueHead = p;
			p->prev = 0;
		}
		p->next = 0;
	}
	cm_StagedRawPacketLen = 0;
	return state.erste_folge;
}
