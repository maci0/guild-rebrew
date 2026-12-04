#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>

int __cdecl gm_RandomMod(int);
ENTITY_SLOT*__cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_ConvertUnitsToAmount(int, unsigned char);
int __cdecl gm_ApplyRandomEntityDefect(int *);
int __cdecl gm_HasActiveSpecialObject(void *, int);
void __cdecl io_FormatTextBuffer(void *, int, ...);
void __cdecl he_PostEntityMessage(int, int, void *, int, int, void *);
int __cdecl cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);

/* ADDRESS: GOLDTL 0x004bb720 */
/* ADDRESS: GOLDDE 0x004a9790 */
unsigned int __cdecl gm_HandleMsg3eGrantBonus(void *request)
{
    char buf[1024];
    ENTITY_SLOT* entity;
    int h;
    unsigned int len;

    h = gm_ConvertUnitsToAmount((gm_RandomMod(5) & 0xffff) + 1, gm_ActiveTownIndex);
    entity = gm_LookupEntityRecordById(*(int *)request);
    if (entity == 0)
    {
        return 1;
    }
    if (gm_HasActiveSpecialObject(entity, 0x290) != 0)
    {
        return 0x400;
    }
    if (gm_ApplyRandomEntityDefect((int *)entity) == 0)
    {
        return 0x400;
    }
    io_FormatTextBuffer(buf, *(unsigned short *)((char *)request + 4) + 0x12e7, h);
    len = strlen(buf);
    he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, 0x100 < len, 0x603, 0);
    cm_RequestTransferCurrencyNoKill(-1, *(int *)request, gm_ActiveTownIndex, h);
    return 0;
}
