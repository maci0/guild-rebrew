#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h" /* NOLINT(readability-duplicate-include): This source also compiles as a standalone translation unit. */
#include "Develop/DieGildeAddOn/command/command_status_queue.h" /* NOLINT(readability-duplicate-include): Standalone compilation needs the command status queue declaration. */
#ifndef REBREW_SERVERDE
#include "Develop/Units/net/net.h"
#else
extern int cm_LastSyncCount;
extern int nt_ClientSocket;
extern int nt_ConnectionClosed;
extern unsigned char* nt_SendBuffer;
#endif

extern int cm_StagedRawPacketLen;
int cm_FlushPendingDataPackets(void);

CLIENT_QUEUED_PACKET cm_ClientPacketPool[0x8000];
CM_COMMAND_STATUS_SLOT cm_CommandStatusQueue[0x8000];
unsigned int cm_CommandTick;
CLIENT_QUEUED_PACKET* cm_ClientPacketQueueHead;

/* ADDRESS: GOLD 0x004c39c0 */
/* ADDRESS: GOLDTL 0x004c4330 */
/* ADDRESS: GOLDDE 0x004b1d40 */
int cm_EnqueueClientPacket(CLIENT_QUEUED_PACKET* queuedInput)
{
	CLIENT_QUEUED_PACKET* p;
	CLIENT_QUEUED_PACKET* q;
	CLIENT_QUEUED_PACKET* last;
	int n;
	int seq;

	if (nt_ConnectionClosed != 0) {
		return -1;
	}
	n = cm_CommandTick + 1;
	seq = n & 0x7fff;
	p = &cm_ClientPacketPool[seq];
	if (nt_ClientSocket != -1 && (*(CLIENT_QUEUED_PACKET**) &nt_SendBuffer) == p) {
		return -1;
	}
	for (q = cm_ClientPacketQueueHead; q != 0; q = q->next) {
		if (q == p) {
			return -1;
		}
	}
	cm_CommandTick = n;
	*p = *queuedInput;
	p->packet_size = ahm_GetCommandPayloadSize((unsigned char*) p);
	p->sender_connection_slot = 0;
	p->status_slot_index = seq;
	p->command_tick = cm_CommandTick;
	p->next_fragment_tick = 0;
	if (queuedInput->type == 0x20 && queuedInput->data[0] == 0xe) {
		cm_LastSyncCount = p->command_tick;
	}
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
	if (cm_StagedRawPacketLen != 0) {
		p->next_fragment_tick = cm_FlushPendingDataPackets();
	}
	return seq;
}

/* Client-only; the German server compiles the functions above. */
#if !defined(REBREW_SERVERDE)
#include "Develop/DieGildeAddOn/command/cm_employ_worker_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
int gm_FindAndReserveEntity(int a, int b, int c);
void* gm_FindAvailableResidence(int a, int b);

/* ADDRESS: GOLDTL 0x004c6090 */
/* ADDRESS: GOLDDE 0x004b3950 */
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind)
{
	char buf[0x9c];
	CM_EMPLOY_WORKER_CMD* buf_record = (CM_EMPLOY_WORKER_CMD*) buf;
	char* available_residence;
	int worker_record;

	buf_record->command_id = cmdt_EMPLOY_WORKER;
	if (player == 0) {
		return -1;
	}
	worker_record = gm_FindAndReserveEntity(player, role_id, worker_kind);
	buf_record->player_id = *(int*) (player + 1);
	if (worker_record != 0) {
		buf_record->worker_id = *(int*) (worker_record + 4);
		if (*(int*) (worker_record + 0x170) == 0) {
			available_residence = gm_FindAvailableResidence(*(unsigned short*) worker_record, player);
		}
		else {
			goto skip;
		}
	}
	else {
		buf_record->worker_id = -1;
		available_residence = gm_FindAvailableResidence(0xffff, player);
	}
	if (available_residence != 0) {
		buf_record->residence_id = *(int*) (available_residence + 1);
	}
	else {
	skip:
		buf_record->residence_id = -1;
	}
	buf_record->assignment_flag.c = assignment_flag;
	buf_record->role_id = role_id;
	buf_record->worker_kind = worker_kind;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

#include "Develop/DieGildeAddOn/command/cm_cut_command55.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
extern ENTITY_SLOT* gm_LookupEntityRecordIn32SlotTable(int id);

/* ADDRESS: GOLD 0x004c5dc0 */
/* ADDRESS: GOLDTL 0x004c6940 */
/* ADDRESS: GOLDDE 0x004b4140 */
int cm_SendCutCommand55(void* entity, int kind, void* data)
{
	char buf[0x9c];
	CM_CUT_COMMAND55* buf_record;
	char* sceneObj;
	char* transform;
	ENTITY_SLOT* target;

	buf_record = (CM_CUT_COMMAND55*) buf;
	buf_record->cutscene_id = *cut_ActiveCutscene;
	buf_record->command_id = 0x55;
	buf_record->event_kind = kind;
	memcpy(buf + 0x35, data, 0x2c);
	if (entity != 0) {
		sceneObj = *(char**) ((char*) entity + 0x184);
		if (sceneObj != 0) {
			transform = *(char**) (sceneObj + 0x34);
			buf_record->position_x = *(int*) (transform + 0x4c);
			buf_record->position_y = *(int*) (transform + 0x50);
			buf_record->position_z = *(int*) (transform + 0x54);
			buf_record->rotation_x = *(int*) (transform + 0x84);
			buf_record->rotation_y = *(int*) (transform + 0x88);
			buf_record->rotation_z = *(int*) (transform + 0x8c);
			buf_record->f_31 = *(int*) ((char*) entity + 0x24);
			if (kind == 2) {
				target = gm_LookupEntityRecordIn32SlotTable(buf_record->target_entity_id);
				if (target != 0) {
					buf_record->f_5d = target->f_24;
				}
			}
		}
	}
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
#endif
