#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
extern int cm_LastEntityId;

#pragma pack(push, 1)
typedef struct CMD_QUEUE_NODE_99 {
	char used;
	char pad[0x90];
	int prev;
	int next;
} CMD_QUEUE_NODE_99;
#pragma pack(pop)
/* SIZE 0x99 */
extern char g_9bade0[];
extern COMMAND_STATUS_SLOT cm_CommandStatusQueue[0x8000];
extern char* cm_CommandQueueHead;
extern char* g_aed200;
extern int ls_SaveVersion;
extern int g_1005760;
extern int g_1005768;
extern unsigned int g_100581c;
extern unsigned int g_aed204;
extern int cm_CommandQueueCount;
extern void * cm_CommandQueueFreeHead;
extern unsigned int cm_CommandSyncEnd;
extern unsigned int cm_CommandSyncStart;
extern unsigned int cm_CommandTick;

int __cdecl ls_ReadVfsDataChecked(void* outBuffer, int elementSize, int elementCount, void* streamCtx);

/* Gold pool and save trailer addresses verified at 0x00520340. */
#if defined(REBREW_GOLD)
#define g_9bade0 ((char*) 0x9367e0)
#define g_aed740 ((CLIENT_QUEUED_PACKET*) 0xa69140)
#define g_aed200 (*(char**) 0xa68c00)
#define g_1005760 (*(int*) 0xf81160)
#define g_1005768 (*(int*) 0xf81168)
#define g_100581c (*(unsigned int*) 0xf8121c)
#define g_aed204 (*(unsigned int*) 0xa68c04)
#elif defined(REBREW_GOLDDE)
#define g_9bade0 ((char*) 0x9629a0)
#define g_aed740 ((CLIENT_QUEUED_PACKET*) 0xa95300)
#define cm_CommandStatusQueue ((COMMAND_STATUS_SLOT*) 0xf5d320)
#define g_aed200 (*(char**) &cm_CommandQueueFreeHead)
#define g_1005760 cm_CommandQueueCount
#define g_1005768 (*(int*) &cm_CommandTick)
#define g_100581c cm_CommandSyncStart
#define g_aed204 cm_CommandSyncEnd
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

	for (r = g_9bade0 + 0x91; (int) r < (int) g_9bade0 + 0x132091; r += 0x99) {
		if (!ls_ReadVfsDataChecked(r - 0x91, 0x99, 1, fp)) {
			goto read_failed;
		}
		if (*(int*) r == -1) {
			*(int*) r = 0;
		} else {
			*(int*) r = (int) &((CMD_QUEUE_NODE_99*) g_9bade0)[*(int*) r];
		}
		if (*(int*) (r + 4) == -1) {
			*(int*) (r + 4) = 0;
		} else {
			*(int*) (r + 4) = (int) &((CMD_QUEUE_NODE_99*) g_9bade0)[*(int*) (r + 4)];
		}
	}
	if (!ls_ReadVfsDataChecked(&n, 4, 1, fp)) {
read_failed: return 0;
	}
	if (n == -1) {
		cm_CommandQueueHead = 0;
	} else {
		cm_CommandQueueHead = (char*) &((CMD_QUEUE_NODE_99*) g_9bade0)[n];
	}
	i = 0;
	if (!ls_ReadVfsDataChecked(&n, 4, 1, fp)) {
		return 0;
	}
	if (n == -1) {
		g_aed200 = 0;
	} else {
		g_aed200 = (char*) &((CMD_QUEUE_NODE_99*) g_9bade0)[n];
	}
	n = (ls_SaveVersion >= 0x1003c) ? 0x8000 : 0x2000;
	for (r = (char*) cm_CommandStatusQueue + 2; (int) r < (int) cm_CommandStatusQueue + 0x50002; r += 0xa) {
		*(int*) (r + 4) = 0;
		*(int*) r = -1;
		*(r - 2) = 1;
	}
	if (n > 0) {
		for (; i < n; i++) {
			if (!ls_ReadVfsDataChecked(&g_aed740[i], 0x99, 1, fp)) {
				return 0;
			}
			if ((int) g_aed740[i].prev == -1) {
				g_aed740[i].prev = 0;
			} else {
				g_aed740[i].prev = &g_aed740[(int) g_aed740[i].prev];
			}
			if ((int) g_aed740[i].next == -1) {
				g_aed740[i].next = 0;
			} else {
				g_aed740[i].next = &g_aed740[(int) g_aed740[i].next];
			}
		}
	}
	i = 0;
	if (!ls_ReadVfsDataChecked(&n, 4, 1, fp)) {
		return 0;
	}
	if (n == -1) {
		g_1005760 = 0;
	} else {
		g_1005760 = (int) &(g_aed740)[n];
	}
	if (!ls_ReadVfsDataChecked(&g_1005768, 4, 1, fp)) {
		return 0;
	}
	n = (ls_SaveVersion >= 0x1003c) ? 0x8000 : 0x2000;
	for (r = (char*) cm_CommandStatusQueue; i < n; i++, r += 0xa) {
		if (!ls_ReadVfsDataChecked(r, 0xa, 1, fp)) {
			return 0;
		}
	}
	if (!ls_ReadVfsDataChecked(&g_100581c, 4, 1, fp)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&g_aed204, 4, 1, fp)) {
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
