#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d3_Universes[];
extern char __cdecl SelectTextureSet(void* e, void* o, unsigned char lod, char refresh);

/* ADDRESS: GOLDTL 0x004fdcf0 */
/* ADDRESS: GOLDDE 0x004e9770 */
void __cdecl d3_UpdateEntityTextureVariant(int* a0)
{
    char* obj;
    char* ctx;
    char* res;
    char* q;
    unsigned int idx;

    idx = 0;
    if (a0 == 0)
        return;
    obj = *(char**) ((char*) a0 + 0x184);
    if (obj == 0)
        return;
    ctx = *(char**) (obj + 0x34);
    res = *(char**) (ctx + 0x1ec) + 0xf4;
#if defined(REBREW_GOLD)
    q = *(char**) (res + 0x10);
#else
    q = *(char**) (res + 0x318);
#endif
    if (*(char**) (obj + 0x88) != d3_Universes) {
#if defined(REBREW_GOLD)
        if (*(int*) (q + 0x1e4) <= 4) {
            idx = (unsigned int) a0[1] % (unsigned int) *(int*) (q + 0x1e4);
        } else {
            idx = (unsigned int) a0[1] & 3;
        }
#else
        if (*(int*) (q + 0x1e8) <= 4) {
            idx = (unsigned int) a0[1] % (unsigned int) *(int*) (q + 0x1e8);
        } else {
            idx = (unsigned int) a0[1] & 3;
        }
#endif
        obj[0x23a] = idx;
    }
    if (ch_RenderSceneId == *(int*) (obj + 0x2c))
        SelectTextureSet(ctx, res, idx, 1);
}