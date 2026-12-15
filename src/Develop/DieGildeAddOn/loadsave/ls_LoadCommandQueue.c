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
/* ADDRESS: GOLDDE 0x0050e5a0 */
int ls_LoadCommandQueue(void* queueStream)
{
	char* r;
	int n;
	int i;

	for (r = (char*) cm_CommandQueuePool + 0x91; (int) r < (int) cm_CommandQueuePool + 0x132091; r += 0x99) {
		if (!ls_ReadVfsDataChecked(r - 0x91, 0x99, 1, queueStream)) {
			goto read_failed;
		}
		if (*(int*) r == -1) {
			*(int*) r = 0;
		}
		else {
			*(int*) r = (int) &((CMD_QUEUE_NODE_99*) cm_CommandQueuePool)[*(int*) r];
		}
		if (*(int*) (r + 4) == -1) {
			*(int*) (r + 4) = 0;
		}
		else {
			*(int*) (r + 4) = (int) &((CMD_QUEUE_NODE_99*) cm_CommandQueuePool)[*(int*) (r + 4)];
		}
	}
	if (!ls_ReadVfsDataChecked(&n, 4, 1, queueStream)) {
	read_failed:
		return 0;
	}
	if (n == -1) {
		cm_CommandQueueHead = 0;
	}
	else {
		cm_CommandQueueHead = (char*) &((CMD_QUEUE_NODE_99*) cm_CommandQueuePool)[n];
	}
	i = 0;
	if (!ls_ReadVfsDataChecked(&n, 4, 1, queueStream)) {
		return 0;
	}
	if (n == -1) {
		cm_CommandQueueFreeHead = 0;
	}
	else {
		cm_CommandQueueFreeHead = (char*) &((CMD_QUEUE_NODE_99*) cm_CommandQueuePool)[n];
	}
	n = (ls_SaveVersion >= 0x1003c) ? 0x8000 : 0x2000;
	for (r = (char*) cm_CommandStatusQueue + 2; (int) r < (int) cm_CommandStatusQueue + 0x50002; r += 0xa) {
		*(int*) (r + 4) = 0;
		*(int*) r = -1;
		*(r - 2) = 1;
	}
	if (n > 0) {
		for (; i < n; i++) {
			if (!ls_ReadVfsDataChecked(&cm_ClientPacketPool[i], 0x99, 1, queueStream)) {
				return 0;
			}
			if ((int) cm_ClientPacketPool[i].prev == -1) {
				cm_ClientPacketPool[i].prev = 0;
			}
			else {
				cm_ClientPacketPool[i].prev = &cm_ClientPacketPool[(int) cm_ClientPacketPool[i].prev];
			}
			if ((int) cm_ClientPacketPool[i].next == -1) {
				cm_ClientPacketPool[i].next = 0;
			}
			else {
				cm_ClientPacketPool[i].next = &cm_ClientPacketPool[(int) cm_ClientPacketPool[i].next];
			}
		}
	}
	i = 0;
	if (!ls_ReadVfsDataChecked(&n, 4, 1, queueStream)) {
		return 0;
	}
	if (n == -1) {
		cm_ClientPacketQueueHead = 0;
	}
	else {
		cm_ClientPacketQueueHead = &cm_ClientPacketPool[n];
	}
	if (!ls_ReadVfsDataChecked(&cm_CommandTick, 4, 1, queueStream)) {
		return 0;
	}
	n = (ls_SaveVersion >= 0x1003c) ? 0x8000 : 0x2000;
	for (r = (char*) cm_CommandStatusQueue; i < n; i++, r += 0xa) {
		if (!ls_ReadVfsDataChecked(r, 0xa, 1, queueStream)) {
			return 0;
		}
	}
	if (!ls_ReadVfsDataChecked(&cm_CommandSyncStart, 4, 1, queueStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&cm_CommandSyncEnd, 4, 1, queueStream)) {
		return 0;
	}
	cm_LastEntityId = 0;
	if (!ls_ReadVfsDataChecked(&cm_LastEntityId, 4, 1, queueStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(((char*) &cm_LastEntityId + 4), 4, 1, queueStream)) {
		return 0;
	}
	return ls_ReadVfsDataChecked(((char*) &cm_LastEntityId + 8), 4, 1, queueStream) != 0;
}
