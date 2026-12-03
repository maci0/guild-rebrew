#include "Develop/DieGildeAddOn/game/object_instance.h"
OBJECT_INSTANCE*__cdecl gm_QueryEntities(int container_id, int arg_count, ...);
OBJECT_INSTANCE*__cdecl gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLDTL 0x0050d270 */
int __cdecl gm_SumContainerCredits(int containerId)
{
    int total;
    OBJECT_INSTANCE* entry;

    total = 0;
    entry = gm_QueryEntities(containerId, 1, 4, 9);
    if (entry != 0) {
        do {
            total += entry->f_e;
            entry = gm_NextEntityQueryMatch();
        } while (entry != 0);
    }
    return total;
}
