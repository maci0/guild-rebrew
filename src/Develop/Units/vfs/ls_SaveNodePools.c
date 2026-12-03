#include "Develop/client_types.h"
extern char* cm_CommandQueueHead;
extern char* g_aed200;
extern int g_1005760;

#pragma pack(push, 1)
typedef struct node99_save {
	char used;
	char pad[0x90];
	unsigned int prev;
	unsigned int next;
} node99_save;
#pragma pack(pop)
extern char cm_LastBuildingId[];
extern int cm_LastEntityId;
extern char cm_LastObjectId[];
/* SIZE 0x99 */

unsigned int __cdecl vfs_fwrite(void* buf, int size, int count, char* stream);

/* Writes the 0x99-byte node pools at 0x9bade0 and 0xaed740 into a save stream,
 * turning each linked-list pointer back into its pool index. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x50a800: addresses read from its body (D18) */
#define ADDR_9BAE71 0x962a31
#else
#define ADDR_9BAE71 0x9bae71
#endif
/* ADDRESS: GOLDTL 0x00521530 */
/* ADDRESS: GOLDDE 0x0050a800 */
int __cdecl ls_SaveNodePools(void* fp)
{
	int index;
	node99_save buf;
	char* r;
	char* cell;

	for (r = (char*) ADDR_9BAE71; (int) r < 0xaece71; r += 0x99) {
		buf = *(node99_save*) (r - 0x91);
		index = *(unsigned int*) r ? (*(unsigned int*) r - 0x9bade0) / 0x99 : 0xffffffff; buf.prev = index;
		index = *(unsigned int*) (r + 4) ? (*(unsigned int*) (r + 4) - 0x9bade0) / 0x99 : 0xffffffff;
		buf.next = index;
		if (vfs_fwrite(&buf, 0x99, 1, fp) <= 0) {
			return 0;
		}
	}
	if ((unsigned int) cm_CommandQueueHead) {
		index = ((unsigned int) cm_CommandQueueHead - 0x9bade0) / 0x99;
	} else {
		index = 0xffffffff;
	}
	if (vfs_fwrite(&index, 4, 1, fp) <= 0) {
		return 0;
	}
	if ((unsigned int) g_aed200) {
		index = ((unsigned int) g_aed200 - 0x9bade0) / 0x99;
	} else {
		index = 0xffffffff;
	}
	if (vfs_fwrite(&index, 4, 1, fp) <= 0) {
		return 0;
	}
	for (r = (char*) 0xaed7d1; (int) r < 0xfb57d1; r += 0x99) {
		buf = *(node99_save*) (r - 0x91);
		index = *(unsigned int*) r ? (*(unsigned int*) r - 0xaed740) / 0x99 : 0xffffffff; buf.prev = index;
		index = *(unsigned int*) (r + 4) ? (*(unsigned int*) (r + 4) - 0xaed740) / 0x99 : 0xffffffff;
		buf.next = index;
		if (vfs_fwrite(&buf, 0x99, 1, fp) <= 0) {
			return 0;
		}
	}
	if ((unsigned int) g_1005760) {
		index = ((unsigned int) g_1005760 - 0xaed740) / 0x99;
	} else {
		index = 0xffffffff;
	}
	if (vfs_fwrite(&index, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) 0x1005768, 4, 1, fp) <= 0) {
		return 0;
	}
	for (cell = (char*) 0xfb5760; (int) cell < 0x1005760; cell += 0xa) {
		if (vfs_fwrite(cell, 0xa, 1, fp) <= 0) {
			return 0;
		}
	}
	if (vfs_fwrite((void*) 0x100581c, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) 0xaed204, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&cm_LastEntityId, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite(cm_LastBuildingId, 4, 1, fp) <= 0) {
		return 0;
	}
	return vfs_fwrite(cm_LastObjectId, 4, 1, fp) != 0;
}
