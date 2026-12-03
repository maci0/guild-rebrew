#include "Develop/DieGildeAddOn/game/game_timestamp.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
BUILDING_RECORD*__cdecl gm_StartFilteredEntitySearch(int arg_count, ...);
void __cdecl cm_RequestChangeBits(int id, int a2, int a3, int a4, int a5);

/* ADDRESS: GOLDTL 0x005641b0 */
/* ADDRESS: GOLDDE 0x0054a360 */
void __cdecl he_StartGebAbreissen(void *event)
{
    BUILDING_RECORD* entity;

    entity = gm_StartFilteredEntitySearch(1, 1, *(int *)((char *)event + 0xac));
    if (entity != 0)
        cm_RequestChangeBits(entity->entity_id.s32, 0x5a, 2, 0x400, 0);
    *(pos14_7f4c00 *)((char *)event + 0x52) = gm_GameTime;
}
