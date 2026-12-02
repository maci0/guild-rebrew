#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"

/* Inferred byte view: native stride and flag, without a string-capacity claim. */
typedef struct D3_UNIVERSE_VIEW {
    char unbekannt_000[0x3d5];
    unsigned char verwendet;
#ifdef REBREW_GOLD
    char unbekannt_3d6[10];
#else
    char unbekannt_3d6[6];
#endif
} D3_UNIVERSE_VIEW;

extern char* sv_SelectedBuilding;
extern char d3_Universes[];
#ifdef REBREW_GOLD
#define d3_FindFreeSceneContext d3_FindFreeSceneContext
#define init_LoadObjektScene fcn_0050d7f0
#endif
int __cdecl d3_FindFreeSceneContext(void);
void __cdecl init_LoadObjektScene(int object_type);

/* ADDRESS: GOLDTL 0x00515540 */
/* ADDRESS: GOLDDE 0x004fffb0 */
int __cdecl init_EnsureObjektSceneContext(char* object)
{
    int index;

    if (((signed char*) init_SceneContextIndices)[*(unsigned short*) object] == -1) {
        if (object == sv_SelectedBuilding) {
            init_LoadObjektScene(*(unsigned short*) object);
        } else {
            index = d3_FindFreeSceneContext();
            if (index == -1) {
                return index;
            }
            ((signed char*) init_SceneContextIndices)[*(unsigned short*) object] = (signed char) index;
            ((D3_UNIVERSE_VIEW*) d3_Universes)[index].verwendet = 1;
            strcpy((char*) &((D3_UNIVERSE_VIEW*) d3_Universes)[index],
                g_item_def_table + *(unsigned short*) object * 0x41 + 1);
        }
    }
    return ((signed char*) init_SceneContextIndices)[*(unsigned short*) object];
}
