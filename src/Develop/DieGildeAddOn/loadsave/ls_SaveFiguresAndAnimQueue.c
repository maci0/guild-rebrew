#include "Develop/DieGildeAddOn/game/ch_queue.h"
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short* lpObjekteINST;
#endif

int vfs_WriteFigure(int a, int b, unsigned int handle);
int ch_GetQueueEntryIndex(int a);
int ch_GetQueueEntryByIndex(int a);
int m_is_tracked(void* object);
unsigned int vfs_fwrite(void* buf, int size, int count, unsigned int handle);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x509290: addresses read from its body (D18) */
#define ADDR_7F4E24 ((int) gm_EntitySlotTable + 0x184)
#elif defined(REBREW_GOLD)
#define ADDR_7F4E24 ((int) gm_EntitySlotTable + 0x184)
#else
#define ADDR_7F4E24 ((int) gm_EntitySlotTable + 0x184)
#endif
#if defined(REBREW_GOLD)
#define OFS_200 0x200
#else
#define OFS_200 0x204
#endif
/* ADDRESS: GOLDTL 0x0051ffc0 */
/* ADDRESS: GOLDDETL 0x00509290 */
/* ADDRESS: GOLD 0x0051b020 */
/* ADDRESS: GOLDDE 0x0051aff0 */
int ls_SaveFiguresAndAnimQueue(unsigned int handle)
{
	CH_QUEUE_SLOT rec;
	int count;
	char flag;
	char* src;
	char* object;
	int i;
	int n;
	int idx;

	count = 0;
	for (i = 0; i < 0x300; i++) {
		if (*(int*) (ADDR_7F4E24 + i * 0x21c) != 0) {
			count++;
		}
	}
	if (vfs_fwrite(&count, 4, 1, handle) <= 0) {
		return 0;
	}
	for (i = ADDR_7F4E24; i < ADDR_7F4E24 + 0x300 * 0x21c; i += 0x21c) {
		n = *(int*) i;
		if (n != 0 && !vfs_WriteFigure(n, *(int*) (i - 0x180), handle)) {
			return 0;
		}
	}
	count = 0;
	for (i = 0; i < 0x5008; i++) {
		idx = *(unsigned short*) ((char*) lpObjekteINST + i * 0x43);
		if (*(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[idx])) == 0x1d) {
			count += 1;
		}
	}
	if (vfs_fwrite(&count, 4, 1, handle) <= 0) {
		return 0;
	}
	for (i = 0; i < 0x5008; i++) {
		src = (char*) lpObjekteINST + i * 0x43;
		idx = *(unsigned short*) src;
		if (*(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[idx])) == 0x1d) {
			n = *(int*) (src + 0x3b);
			if (vfs_WriteFigure(n, *(int*) (src + 2), handle) == 0) {
				return 0;
			}
		}
	}
	for (i = 0; i < 0x7d0; i++) {
		src = ch_ActionQueuePool + i * 0x194;
		if (src[9] != 0) {
			*(int*) (src + 0x14) = *(int*) *(int*) (src + 0x14);
			*(int*) (src + 0x24) = ch_GetQueueEntryIndex(*(int*) (src + 0x24));
			*(int*) (src + 0x28) = ch_GetQueueEntryIndex(*(int*) (src + 0x28));
		}
		else {
			memset(src, 0, 0x194);
		}
	}
	for (i = 0; i < 0x7d0; i++) {
		flag = 0;
		memset(&rec, 0, 0x194);
		src = ch_ActionQueuePool + i * 0x194;
		idx = *(int*) (src + 0x14);
		if (idx >= 0 && idx < 0x300) {
			object = *(char**) ((char*) ch_CharacterSlots + idx * 4);
			if (!m_is_tracked(object)) {
#ifdef NOASM
				{
					__declspec(dllimport) void __stdcall DebugBreak(void);

					DebugBreak();
				}
#else
				/* Debugger breakpoint on a failed pointer check; no registers used. Asm
				 * because MSVC 6 has no breakpoint intrinsic. */
				/* clang-format off */
				__asm {
					int 3 ; breakpoint trap
				}
				/* clang-format on */
#endif
			}
			if (object != 0 && *(int*) (*(char**) (object + 0x34) + OFS_200) != 0) {
				flag = src[9];
				memcpy(&rec, src, 0x194);
				if (vfs_fwrite(&flag, 1, 1, handle) <= 0) {
					return 0;
				}
			}
			else if (vfs_fwrite(&flag, 1, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0xc, 4, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x14, 4, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x30, 0x20, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x50, 0x20, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0xf0, 0xa0, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x190, 1, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x24, 4, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x28, 4, 1, handle) <= 0) {
				return 0;
			}
		}
	}
	for (i = 0; i < 0x7d0; i++) {
		src = ch_ActionQueuePool + i * 0x194;
		if (src[9] != 0) {
			*(int*) (src + 0x14) = *(int*) ((char*) ch_CharacterSlots + *(int*) (src + 0x14) * 4);
			*(int*) (src + 0x24) = ch_GetQueueEntryByIndex(*(int*) (src + 0x24));
			*(int*) (src + 0x28) = ch_GetQueueEntryByIndex(*(int*) (src + 0x28));
		}
	}
	return 1;
}
