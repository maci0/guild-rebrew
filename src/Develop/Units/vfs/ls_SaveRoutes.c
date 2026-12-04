#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Unassigned/unassigned.h"
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int, int);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
unsigned int __cdecl vfs_fwrite(void*, int, int, void*);


/* ADDRESS: GOLD 0x004bff40 */
/* ADDRESS: GOLDTL 0x004c0740 */
/* ADDRESS: GOLDDE 0x004ae2c0 */
int __cdecl ls_SaveRoutes(void* stream)
{
	int count;
	OBJECT_INSTANCE* q;
	char* n;

	count = 0;
	for (q = gm_QueryEntities(0, 2, 7, 4, 0x1d); q != 0; q = gm_NextEntityQueryMatch()) {
		if (q->f_29.p != 0)
			count += rt_CountRoutePoints(q->f_29.p);
	}
	if (!(vfs_fwrite(&count, 4, 1, stream) > 0))
		return 0;
	for (q = gm_QueryEntities(0, 2, 7, 4, 0x1d); q != 0; q = gm_NextEntityQueryMatch()) {
		if (q->f_29.p != 0) {
			for (n = q->f_29.p; n != 0; n = *(char**) (n + 0x3c)) {
				if (!(vfs_fwrite(n, 4, 1, stream) > 0))
					return 0;
				if (!(vfs_fwrite(n + 4, 4, 1, stream) > 0))
					return 0;
				if (!(vfs_fwrite(n + 8, 0x18, 1, stream) > 0))
					return 0;
				if (!(vfs_fwrite(n + 0x20, 0x18, 1, stream) > 0))
					return 0;
			}
		}
	}
	return 1;
}
