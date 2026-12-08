#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct VfsEntry {
	char name[0x30];
	int offset;
	void* data;
	int size;
	int kind;
	int refs;
	int flags;
	int stamp;
	char pad[8];
} VfsEntry;
/* SIZE 0x54 */

extern int d2_ResourceCount;
extern int d2_ResourceCacheBytes;
extern volatile int gm_GameTicks;
extern int g_6ed91c;
extern int g_6ed920;

void d2_FreeAnimTrackList(void* p);

/* ADDRESS: GOLDTL 0x00465850 */
/* ADDRESS: GOLDDE 0x00459480 */
/* ADDRESS: GOLD 0x00468790 */
int vfs_EvictOldestCacheEntry(void)
{
	int i;
	int best;
#if defined(REBREW_GOLD)
	unsigned int stamp;
	int count;
	char* flags;
	unsigned int entryStamp;
#else
	int stamp;
#endif

#if defined(REBREW_GOLD)
	count = g_6ed91c;
	i = 1;
	best = -1;
	stamp = gm_GameTicks;
	if (i < count) {
		flags = d2_FileObjTable + sizeof(VfsEntry) + 0x44;
		do {
			entryStamp = *(unsigned int*)(flags + 4);
			if (entryStamp < stamp && *(int*)(flags - 4) <= 0 && !(*flags & 1)
			    && *(void**)(flags - 0x10) != 0 && *(int*)(flags - 0xc) != 0) {
				stamp = entryStamp;
				best = i;
			}
			i++;
			flags += sizeof(VfsEntry);
		} while (i < count);
	}
#else
	best = -1;
	stamp = gm_GameTicks;
	for (i = 1; i < d2_ResourceCount; i++) {
		if (((VfsEntry*)d2_FileObjTable)[i].stamp < stamp && ((VfsEntry*)d2_FileObjTable)[i].refs <= 0 && !(((VfsEntry*)d2_FileObjTable)[i].flags & 1)
		    && ((VfsEntry*)d2_FileObjTable)[i].data != 0 && ((VfsEntry*)d2_FileObjTable)[i].size != 0) {
			stamp = ((VfsEntry*)d2_FileObjTable)[i].stamp;
			best = i;
		}
	}
#endif
	if (best == -1) {
		return 0;
	}
#if defined(REBREW_GOLD)
	m_FreeTracked(((VfsEntry*)d2_FileObjTable)[best].data);
	((VfsEntry*)d2_FileObjTable)[best].data = 0;
	((VfsEntry*)d2_FileObjTable)[best].data = 0;
	g_6ed920 -= ((VfsEntry*)d2_FileObjTable)[best].size;
#else
	if (((VfsEntry*)d2_FileObjTable)[best].kind < 0x10) {
		d2_FreeAnimTrackList(((VfsEntry*)d2_FileObjTable)[best].data);
	} else {
		m_FreeTracked(((VfsEntry*)d2_FileObjTable)[best].data);
		((VfsEntry*)d2_FileObjTable)[best].data = 0;
	}
	((VfsEntry*)d2_FileObjTable)[best].data = 0;
	d2_ResourceCacheBytes -= ((VfsEntry*)d2_FileObjTable)[best].size;
#endif
	return 1;
}
