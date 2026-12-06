#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct AI_LAW_ENTITY AI_LAW_ENTITY;
struct AI_LAW_ENTITY { unsigned char pad_000[0xac]; float fac; unsigned char pad_0b0[0xb4]; unsigned char f164; };
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* ADDRESS: GOLDTL 0x00490c10 */
/* ADDRESS: GOLDDE 0x0047fac0 */
int ai_CheckLaw0x07(AI_LAW_ENTITY* entity, int unused, int* out)
{
    GM_LAW_ENTRY buf;
    int v;
    int t;

    gm_MapEntityStatRange(entity->f164);
    v = ((entity->fac - 2.0f) * 5.0f);
    t = v < 4 ? v : 4;
    t = t < 1 ? 1 : t;
    gm_GetLawEntry(7, &buf);
    if (t != buf.value) {
        *out = t;
        return 1;
    }
    return 0;
}
