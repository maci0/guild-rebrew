/* gm_SumQueryEntryValues — sum one field over the query matches. */

#include "Develop/DieGildeAddOn/game/object_instance.h"
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLDTL 0x0050b810 */
/* ADDRESS: GOLDDE 0x004f8000 */
int __cdecl gm_SumQueryEntryValues(int list)
{
	OBJECT_INSTANCE* entry;
	int total;

	total = 0;
	entry = gm_QueryEntities(list, 1, 4, 9);
	while (entry != 0) {
		total = total + entry->f_e;
		entry = gm_NextEntityQueryMatch();
	}
	return total;
}
