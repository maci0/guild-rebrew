#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command_status_queue.h"

#pragma pack(push, 1)
typedef struct node99_save {
	char used;
	char pad[0x90];
	unsigned int prev;
	unsigned int next;
} node99_save;
#pragma pack(pop)
/* SIZE 0x99 */

unsigned int vfs_fwrite(void* buf, int size, int count, char* stream);

/* Writes the 0x99-byte command and client packet pools into a save stream,
 * turning each linked-list pointer back into its pool index. */
/* ADDRESS: GOLDTL 0x00521530 */
/* ADDRESS: GOLDDE 0x0050a800 */
int ls_SaveNodePools(void* fp)
{
	int index;
	node99_save buf;
	char* r;
	char* cell;

	for (r = (char*) cm_CommandQueuePool + 0x91; (int) r < (int) ((char*) cm_CommandQueuePool + 0x132091); r += 0x99) {
		buf = *(node99_save*) (r - 0x91);
		index = *(unsigned int*) r ? (*(unsigned int*) r - (unsigned int) cm_CommandQueuePool) / 0x99 : 0xffffffff;
		buf.prev = index;
		index = *(unsigned int*) (r + 4) ? (*(unsigned int*) (r + 4) - (unsigned int) cm_CommandQueuePool) / 0x99
										 : 0xffffffff;
		buf.next = index;
		if (vfs_fwrite(&buf, 0x99, 1, fp) <= 0) {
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
		buf = *(node99_save*) (r - 0x91);
		index = *(unsigned int*) r ? (*(unsigned int*) r - (unsigned int) cm_ClientPacketPool) / 0x99 : 0xffffffff;
		buf.prev = index;
		index = *(unsigned int*) (r + 4) ? (*(unsigned int*) (r + 4) - (unsigned int) cm_ClientPacketPool) / 0x99
										 : 0xffffffff;
		buf.next = index;
		if (vfs_fwrite(&buf, 0x99, 1, fp) <= 0) {
			return 0;
		}
	}
	if ((unsigned int) cm_CommandQueueCount) {
		index = ((unsigned int) cm_CommandQueueCount - (unsigned int) cm_ClientPacketPool) / 0x99;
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
		if (vfs_fwrite(cm_LastBuildingId, 4, 1, fp) <= 0) {
			return 0;
		}
		return vfs_fwrite(cm_LastObjectId, 4, 1, fp) > 0;
	}
}
