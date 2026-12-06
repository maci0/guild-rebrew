#include <string.h>

typedef struct {
    int tag;
    int obj;
    int id;
    int xc;
    float f;
    int x14;
} Msg18F;

extern float g_6628a8;
extern float g_6628a0;

int __cdecl ahm_CheckFlag(void* p);
int __cdecl ahm_FindRecipeSlot(void* p, int id);
int __cdecl cm_RequestAhmCommand(void* m);

/* ADDRESS: GOLDDE 0x004dae00 */
/* ADDRESS: GOLDTL 0x004eea30 */
int __cdecl ahm_RequestSetMatchingSlotValue(void* obj, int id, float fraction)
{
    Msg18F m;
    int positive;

    if (ahm_CheckFlag(obj) == 0) {
        return -1;
    }
    if (ahm_FindRecipeSlot(obj, id) == 0) {
        return -1;
    }
    memset(&m, 0, sizeof(m));
    m.tag = 0x61535263;
    m.obj = *(int*) ((char*) obj + 4);
    m.id = id;
    if ((positive = fraction > g_6628a8) && fraction < g_6628a0) {
        m.f = fraction;
    } else if (!positive) {
        m.f = 0.0f;
    } else {
        m.f = 1.0f;
    }
    return cm_RequestAhmCommand(&m);
}
