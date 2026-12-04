#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>

extern char gm_EntitySlotTable[];
extern unsigned char g_entity_type_bytes[];
extern char gm_WorkerMaleHeadSets[];
extern char gm_WorkerFemaleHeadSets[];
extern char g_SpyHeadSets[];
extern char gm_FemaleHeadSets[];
extern char gm_MaleHeadSets[];
int __cdecl gm_RandomMod(unsigned short);
void __cdecl gm_ResolveHeadIconSlots(void*);

typedef struct {
    int id;
    char name[0x30];
    int value[4];
} CHARACTER_PORTRAIT_SPEC;

/* ADDRESS: GOLD 0x004fb390 */
CHARACTER_PORTRAIT_SPEC* __cdecl gm_LookupPortraitSpec(unsigned int player)
{
    CHARACTER_PORTRAIT_SPEC* table;
    CHARACTER_PORTRAIT_SPEC* current;
    CHARACTER_PORTRAIT_SPEC* result;
    unsigned char kind;
    int i;
    int value;
    unsigned int off;

    table = 0;
    i = 0;
    off = player * 0x21c;
    kind = g_entity_type_bytes[off];
    if (!kind && (float) *(unsigned short*) (gm_EntityAgeField + off)
        < *(float*) (gm_EntityAgeLimitField + off)) {
        if (gm_EntitySlotTable[off + 9])
            return (CHARACTER_PORTRAIT_SPEC*) 0x6118d0;
        return (CHARACTER_PORTRAIT_SPEC*) 0x611888;
    }
    if (gm_EntitySlotTable[off + 0x1f4] && *(int*) (gm_EntitySlotTable + off + 0x18c) != -1) {
        value = *(int*) (gm_EntitySlotTable + off + 0x18c);
        *(int*) 0x6f1bb0 = (*(int*) 0x6f1bb0 + 1) % 8;
        result = (CHARACTER_PORTRAIT_SPEC*) 0x91ac40 + *(int*) 0x6f1bb0;
        strcpy(result->name, gm_EntitySlotTable + off + 0x1f4);
        value -= 0x639;
        result->value[0] = value;
        result->value[1] = value;
        result->value[2] = value;
        result->value[3] = value;
        return result;
    }
    if (gm_EntitySlotTable[off + 2] == 0x11)
        return (CHARACTER_PORTRAIT_SPEC*) g_SpyHeadSets + (unsigned short) gm_RandomMod(3);
    if (kind) {
        if (gm_EntitySlotTable[off + 9] == 0)
            table = (CHARACTER_PORTRAIT_SPEC*) gm_MaleHeadSets;
        else if (gm_EntitySlotTable[off + 9] == 1)
            table = (CHARACTER_PORTRAIT_SPEC*) gm_FemaleHeadSets;
        current = table;
        do {
            if (!current->id)
                break;
            if (current->id == kind) {
                result = table + i;
                gm_ResolveHeadIconSlots(result);
                return result;
            }
            i++;
            current++;
        } while (i < 0x5f);
        return table + i;
    }
    kind = *(unsigned char*) (gm_EntitySlotTable + off + 0x165);
    if (kind) {
        if (gm_EntitySlotTable[off + 9] == 0)
            table = (CHARACTER_PORTRAIT_SPEC*) gm_WorkerMaleHeadSets;
        else if (gm_EntitySlotTable[off + 9] == 1)
            table = (CHARACTER_PORTRAIT_SPEC*) gm_WorkerFemaleHeadSets;
        current = table;
        do {
            if (!current->id) {
                if (i < 0x23)
                    return table + i;
                break;
            }
            if (current->id == kind) {
                result = table + i;
                gm_ResolveHeadIconSlots(result);
                return result;
            }
            i++;
            current++;
        } while (i < 0x23);
    }
    if (gm_EntitySlotTable[off + 9] == 0)
        table = (CHARACTER_PORTRAIT_SPEC*) gm_WorkerMaleHeadSets;
    else if (gm_EntitySlotTable[off + 9] == 1)
        table = (CHARACTER_PORTRAIT_SPEC*) gm_WorkerFemaleHeadSets;
    return table;
}
