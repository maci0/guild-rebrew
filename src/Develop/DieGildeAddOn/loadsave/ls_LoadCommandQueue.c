#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

#pragma pack(push, 1)
typedef struct CMD_QUEUE_NODE_99 {
	char used;
	char pad[0x90];
	int prev;
	int next;
} CMD_QUEUE_NODE_99;
#pragma pack(pop)
/* SIZE 0x99 */
extern char cm_CommandQueuePool[];
extern COMMAND_STATUS_SLOT cm_CommandStatusQueue[0x8000];
extern int cm_CommandQueueCount;
extern int cm_CommandTick;
extern unsigned int cm_CommandSyncStart;
extern unsigned int cm_CommandSyncEnd;


/* Gold pool and save trailer addresses verified at 0x00520340. */
#if defined(REBREW_GOLD)
#define cm_CommandQueuePool ((char*) 0x9367e0)
#define cm_ClientPacketPool ((CLIENT_QUEUED_PACKET*) 0xa69140)
#define cm_CommandQueueFreeHead (*(char**) 0xa68c00)
#define cm_CommandTick (*(int*) 0xf81168)
#define cm_CommandSyncStart (*(unsigned int*) 0xf8121c)
#define cm_CommandSyncEnd (*(unsigned int*) 0xa68c04)
#elif defined(REBREW_GOLDDE)
#define cm_CommandQueuePool ((char*) 0x9629a0)
#define cm_ClientPacketPool ((CLIENT_QUEUED_PACKET*) 0xa95300)
#define cm_CommandTick (*(int*) &cm_CommandTick)
#else
#endif

/* Loads the 0x99-byte node pool at 0x9bade0 and the parallel cell table at
 * 0xfb5760 from a save stream, turning the stored link indices back into
 * absolute addresses. */
/* ADDRESS: GOLDTL 0x005252d0 */
/* ADDRESS: GOLDDE 0x0050e5a0 */
int __cdecl ls_LoadCommandQueue(void* fp)
{
	char* r;
	int n;
	int i;

	for (r = cm_CommandQueuePool + 0x91; (int) r < (int) cm_CommandQueuePool + 0x132091; r += 0x99) {
		if (!ls_ReadVfsDataChecked(r - 0x91, 0x99, 1, fp)) {
			goto read_failed;
		}
		if (*(int*) r == -1) {
			*(int*) r = 0;
		} else {
			*(int*) r = (int) &((CMD_QUEUE_NODE_99*) cm_CommandQueuePool)[*(int*) r];
		}
		if (*(int*) (r + 4) == -1) {
			*(int*) (r + 4) = 0;
		} else {
			*(int*) (r + 4) = (int) &((CMD_QUEUE_NODE_99*) cm_CommandQueuePool)[*(int*) (r + 4)];
		}
	}
	if (!ls_ReadVfsDataChecked(&n, 4, 1, fp)) {
read_failed: return 0;
	}
	if (n == -1) {
		cm_CommandQueueHead = 0;
	} else {
		cm_CommandQueueHead = (char*) &((CMD_QUEUE_NODE_99*) cm_CommandQueuePool)[n];
	}
	i = 0;
	if (!ls_ReadVfsDataChecked(&n, 4, 1, fp)) {
		return 0;
	}
	if (n == -1) {
		cm_CommandQueueFreeHead = 0;
	} else {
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
			if (!ls_ReadVfsDataChecked(&cm_ClientPacketPool[i], 0x99, 1, fp)) {
				return 0;
			}
			if ((int) cm_ClientPacketPool[i].prev == -1) {
				cm_ClientPacketPool[i].prev = 0;
			} else {
				cm_ClientPacketPool[i].prev = &cm_ClientPacketPool[(int) cm_ClientPacketPool[i].prev];
			}
			if ((int) cm_ClientPacketPool[i].next == -1) {
				cm_ClientPacketPool[i].next = 0;
			} else {
				cm_ClientPacketPool[i].next = &cm_ClientPacketPool[(int) cm_ClientPacketPool[i].next];
			}
		}
	}
	i = 0;
	if (!ls_ReadVfsDataChecked(&n, 4, 1, fp)) {
		return 0;
	}
	if (n == -1) {
		cm_CommandQueueCount = 0;
	} else {
		cm_CommandQueueCount = (int) &(cm_ClientPacketPool)[n];
	}
	if (!ls_ReadVfsDataChecked(&cm_CommandTick, 4, 1, fp)) {
		return 0;
	}
	n = (ls_SaveVersion >= 0x1003c) ? 0x8000 : 0x2000;
	for (r = (char*) cm_CommandStatusQueue; i < n; i++, r += 0xa) {
		if (!ls_ReadVfsDataChecked(r, 0xa, 1, fp)) {
			return 0;
		}
	}
	if (!ls_ReadVfsDataChecked(&cm_CommandSyncStart, 4, 1, fp)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&cm_CommandSyncEnd, 4, 1, fp)) {
		return 0;
	}
	cm_LastEntityId = 0;
	if (!ls_ReadVfsDataChecked(&cm_LastEntityId, 4, 1, fp)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(((char*) &cm_LastEntityId + 4), 4, 1, fp)) {
		return 0;
	}
	return ls_ReadVfsDataChecked(((char*) &cm_LastEntityId + 8), 4, 1, fp) != 0;
}
