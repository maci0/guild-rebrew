#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#pragma pack(push, 1)
typedef struct QUEUED_NODE_SAVE_VIEW {
	unsigned char type;
	char packet_fields[0x90];
	unsigned int previous_node_index;
	unsigned int next_node_index;
} QUEUED_NODE_SAVE_VIEW;
#pragma pack(pop)
/* SIZE 0x99 */

unsigned int vfs_fwrite(void* buf, int size, int count, char* stream);

/* Writes the 0x99-byte command and client packet pools into a save stream,
 * turning each linked-list pointer back into its pool index. */
/* ADDRESS: GOLDTL 0x00521530 */
/* ADDRESS: GOLDDETL 0x0050a800 */
/* ADDRESS: GOLDDE 0x0051c560 */
int ls_SaveNodePools(void* fp)
{
	int index;
	QUEUED_NODE_SAVE_VIEW saved_node;
	char* r;
	char* cell;

	for (r = (char*) cm_CommandQueuePool + 0x91; (int) r < (int) ((char*) cm_CommandQueuePool + 0x132091); r += 0x99) {
		saved_node = *(QUEUED_NODE_SAVE_VIEW*) (r - 0x91);
		index = *(unsigned int*) r ? (*(unsigned int*) r - (unsigned int) cm_CommandQueuePool) / 0x99 : 0xffffffff;
		saved_node.previous_node_index = index;
		index = *(unsigned int*) (r + 4) ? (*(unsigned int*) (r + 4) - (unsigned int) cm_CommandQueuePool) / 0x99
										 : 0xffffffff;
		saved_node.next_node_index = index;
		if (vfs_fwrite(&saved_node, 0x99, 1, fp) <= 0) {
			return 0;
		}
	}
	if ((unsigned int) cm_CommandQueueHead) {
		index = ((unsigned int) cm_CommandQueueHead - (unsigned int) cm_CommandQueuePool) / 0x99;
	}
	else {
		index = 0xffffffff;
	}
	if (vfs_fwrite(&index, 4, 1, fp) <= 0) {
		return 0;
	}
	if ((unsigned int) cm_CommandQueueFreeHead) {
		index = ((unsigned int) cm_CommandQueueFreeHead - (unsigned int) cm_CommandQueuePool) / 0x99;
	}
	else {
		index = 0xffffffff;
	}
	if (vfs_fwrite(&index, 4, 1, fp) <= 0) {
		return 0;
	}
	for (r = (char*) cm_ClientPacketPool + 0x91; (int) r < (int) ((char*) cm_ClientPacketPool + 0x4c8091); r += 0x99) {
		saved_node = *(QUEUED_NODE_SAVE_VIEW*) (r - 0x91);
		index = *(unsigned int*) r ? (*(unsigned int*) r - (unsigned int) cm_ClientPacketPool) / 0x99 : 0xffffffff;
		saved_node.previous_node_index = index;
		index = *(unsigned int*) (r + 4) ? (*(unsigned int*) (r + 4) - (unsigned int) cm_ClientPacketPool) / 0x99
										 : 0xffffffff;
		saved_node.next_node_index = index;
		if (vfs_fwrite(&saved_node, 0x99, 1, fp) <= 0) {
			return 0;
		}
	}
	if ((unsigned int) cm_ClientPacketQueueHead) {
		index = ((unsigned int) cm_ClientPacketQueueHead - (unsigned int) cm_ClientPacketPool) / 0x99;
	}
	else {
		index = 0xffffffff;
	}
	if (vfs_fwrite(&index, 4, 1, fp) <= 0) {
		return 0;
	}
	else {
		if (vfs_fwrite(&cm_CommandTick, 4, 1, fp) <= 0) {
			return 0;
		}
		for (cell = (char*) cm_CommandStatusQueue; (int) cell < (int) (cm_CommandStatusQueue + 0x8000); cell += 0xa) {
			if (vfs_fwrite(cell, 0xa, 1, fp) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&cm_CommandSyncStart, 4, 1, fp) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cm_CommandSyncEnd, 4, 1, fp) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cm_LastEntityId, 4, 1, fp) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cm_LastBuildingId, 4, 1, fp) <= 0) {
			return 0;
		}
		return vfs_fwrite(&cm_LastObjectId, 4, 1, fp) > 0;
	}
}
