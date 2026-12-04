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
// SIZE 0x54

extern int d2_ResourceCount;
extern int d2_ResourceCacheBytes;
extern volatile int gm_GameTicks;

void __cdecl d2_FreeAnimTrackList(void* p);

/* ADDRESS: GOLDTL 0x00465850 */
/* ADDRESS: GOLDDE 0x00459480 */
/* ADDRESS: GOLD 0x00468790 */
int __cdecl vfs_EvictOldestCacheEntry(void)
{
	int i;
	int best;
#if defined(REBREW_GOLD)
	unsigned int stamp;
	int count;
#else
	int stamp;
#endif

#if defined(REBREW_GOLD)
	count = *(int*) 0x6ed91c;
	best = -1;
	stamp = gm_GameTicks;
	for (i = 1; i < count; i++) {
		if ((unsigned int)((VfsEntry*)d2_FileObjTable)[i].stamp < stamp && ((VfsEntry*)d2_FileObjTable)[i].refs <= 0 && !(((VfsEntry*)d2_FileObjTable)[i].flags & 1)
		    && ((VfsEntry*)d2_FileObjTable)[i].data != 0 && ((VfsEntry*)d2_FileObjTable)[i].size != 0) {
			stamp = ((VfsEntry*)d2_FileObjTable)[i].stamp;
			best = i;
		}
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
	*(int*) 0x6ed920 -= ((VfsEntry*)d2_FileObjTable)[best].size;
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
