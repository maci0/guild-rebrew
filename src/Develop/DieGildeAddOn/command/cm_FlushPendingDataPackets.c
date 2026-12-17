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
/* ADDRESS: GOLDDETL 0x004b1aa0 */
int cm_FlushPendingDataPackets(void)
{
	CLIENT_QUEUED_PACKET* fragment_packet;
	CLIENT_QUEUED_PACKET* queue_tail;
	struct {
		int daten_offset;
		CLIENT_QUEUED_PACKET* voriges;
		int erste_folge;
	} state;
	int status_slot;

	if (cm_StagedRawPacketLen == 0) {
		return 0;
	}
	if (nt_ConnectionClosed != 0) {
		return 0;
	}
	state.voriges = 0;
	state.erste_folge = cm_CommandTick + 1;
	for (state.daten_offset = 0; state.daten_offset < cm_StagedRawPacketLen; state.daten_offset += 0x80) {
		status_slot = (cm_CommandTick += 1) & 0x7fff;
		fragment_packet = &cm_ClientPacketPool[status_slot];
		fragment_packet->type = 7;
		fragment_packet->packet_size = ahm_GetCommandPayloadSize((unsigned char*) fragment_packet);
		*(PKT99_PAYLOAD*) fragment_packet->data = *(PKT99_PAYLOAD*) (cm_RawPacketPayloadBuf + state.daten_offset);
		fragment_packet->sender_connection_slot = 0;
		fragment_packet->status_slot_index = status_slot;
		fragment_packet->command_tick = cm_CommandTick;
		fragment_packet->next_fragment_tick = 0;
		if (state.voriges != 0) {
			state.voriges->next_fragment_tick = cm_CommandTick;
		}
		state.voriges = fragment_packet;
		cm_CommandStatusQueue[status_slot].status = 0;
		cm_CommandStatusQueue[status_slot].sequence_id = status_slot;
		queue_tail = cm_ClientPacketQueueHead;
		if (queue_tail != 0) {
			while (queue_tail->next != 0) {
				queue_tail = queue_tail->next;
			}
			fragment_packet->prev = queue_tail;
			queue_tail->next = fragment_packet;
		}
		else {
			cm_ClientPacketQueueHead = fragment_packet;
			fragment_packet->prev = 0;
		}
		fragment_packet->next = 0;
	}
	cm_StagedRawPacketLen = 0;
	return state.erste_folge;
}
