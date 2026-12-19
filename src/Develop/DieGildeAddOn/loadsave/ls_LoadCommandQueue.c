#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/client_types.h"

#pragma pack(push, 1)
typedef struct CMD_QUEUE_NODE_99 {
	unsigned char type;
	char packet_fields[0x90];
	struct CMD_QUEUE_NODE_99* prev;
	struct CMD_QUEUE_NODE_99* next;
} CMD_QUEUE_NODE_99;
#pragma pack(pop)
/* SIZE 0x99 */
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
extern unsigned int cm_CommandSyncStart;
extern unsigned int cm_CommandSyncEnd;

/* Loads the 0x99-byte node pool at 0x9bade0 and the parallel cell table at
 * 0xfb5760 from a save stream, turning the stored link indices back into
 * absolute addresses. */
/* ADDRESS: GOLD 0x00520340 */
/* ADDRESS: GOLDTL 0x005252d0 */
/* ADDRESS: GOLDDETL 0x0050e5a0 */
int ls_LoadCommandQueue(void* queueStream)
{
	char* record_cursor;
	int stored_index_or_count;
	int entry_index;

	for (record_cursor = (char*) cm_CommandQueuePool + 0x91; (int) record_cursor < (int) cm_CommandQueuePool + 0x132091;
		 record_cursor += 0x99) {
		if (!ls_ReadVfsDataChecked(record_cursor - 0x91, 0x99, 1, queueStream)) {
			goto read_failed;
		}
		if (*(int*) record_cursor == -1) {
			*(int*) record_cursor = 0;
		}
		else {
			*(int*) record_cursor = (int) &((CMD_QUEUE_NODE_99*) cm_CommandQueuePool)[*(int*) record_cursor];
		}
		if (*(int*) (record_cursor + 4) == -1) {
			*(int*) (record_cursor + 4) = 0;
		}
		else {
			*(int*) (record_cursor + 4) =
				(int) &((CMD_QUEUE_NODE_99*) cm_CommandQueuePool)[*(int*) (record_cursor + 4)];
		}
	}
	if (!ls_ReadVfsDataChecked(&stored_index_or_count, 4, 1, queueStream)) {
	read_failed:
		return 0;
	}
	if (stored_index_or_count == -1) {
		cm_CommandQueueHead = 0;
	}
	else {
		cm_CommandQueueHead = (char*) &((CMD_QUEUE_NODE_99*) cm_CommandQueuePool)[stored_index_or_count];
	}
	entry_index = 0;
	if (!ls_ReadVfsDataChecked(&stored_index_or_count, 4, 1, queueStream)) {
		return 0;
	}
	if (stored_index_or_count == -1) {
		cm_CommandQueueFreeHead = 0;
	}
	else {
		cm_CommandQueueFreeHead = (char*) &((CMD_QUEUE_NODE_99*) cm_CommandQueuePool)[stored_index_or_count];
	}
	stored_index_or_count = (ls_SaveVersion >= 0x1003c) ? 0x8000 : 0x2000;
	for (record_cursor = (char*) cm_CommandStatusQueue + 2; (int) record_cursor < (int) cm_CommandStatusQueue + 0x50002;
		 record_cursor += 0xa) {
		*(int*) (record_cursor + 4) = 0;
		*(int*) record_cursor = -1;
		*(record_cursor - 2) = 1;
	}
	if (stored_index_or_count > 0) {
		for (; entry_index < stored_index_or_count; entry_index++) {
			if (!ls_ReadVfsDataChecked(&cm_ClientPacketPool[entry_index], 0x99, 1, queueStream)) {
				return 0;
			}
			if ((int) cm_ClientPacketPool[entry_index].prev == -1) {
				cm_ClientPacketPool[entry_index].prev = 0;
			}
			else {
				cm_ClientPacketPool[entry_index].prev =
					&cm_ClientPacketPool[(int) cm_ClientPacketPool[entry_index].prev];
			}
			if ((int) cm_ClientPacketPool[entry_index].next == -1) {
				cm_ClientPacketPool[entry_index].next = 0;
			}
			else {
				cm_ClientPacketPool[entry_index].next =
					&cm_ClientPacketPool[(int) cm_ClientPacketPool[entry_index].next];
			}
		}
	}
	entry_index = 0;
	if (!ls_ReadVfsDataChecked(&stored_index_or_count, 4, 1, queueStream)) {
		return 0;
	}
	if (stored_index_or_count == -1) {
		cm_ClientPacketQueueHead = 0;
	}
	else {
		cm_ClientPacketQueueHead = &cm_ClientPacketPool[stored_index_or_count];
	}
	if (!ls_ReadVfsDataChecked(&cm_CommandTick, 4, 1, queueStream)) {
		return 0;
	}
	stored_index_or_count = (ls_SaveVersion >= 0x1003c) ? 0x8000 : 0x2000;
	if (entry_index < stored_index_or_count) {
		for (record_cursor = (char*) cm_CommandStatusQueue; entry_index < stored_index_or_count;
			 entry_index++, record_cursor += 0xa) {
			if (!ls_ReadVfsDataChecked(record_cursor, 0xa, 1, queueStream)) {
				return 0;
			}
		}
		entry_index = 0;
	}
	if (!ls_ReadVfsDataChecked(&cm_CommandSyncStart, 4, 1, queueStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&cm_CommandSyncEnd, 4, 1, queueStream)) {
		return 0;
	}
	cm_LastEntityId = entry_index;
	if (!ls_ReadVfsDataChecked(&cm_LastEntityId, 4, 1, queueStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(cm_LastBuildingId, 4, 1, queueStream)) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(cm_LastObjectId, 4, 1, queueStream)) {
		return 1;
	}
	return 0;
}
