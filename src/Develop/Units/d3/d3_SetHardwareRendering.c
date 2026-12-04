#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

char __cdecl d3_VisitSceneNodes(char*, char*, unsigned int, void (__cdecl*)(char*));
void __cdecl d3_ResetFloorTileCache(void);
void __cdecl d3_InvalidateSceneRenderCache(unsigned char);
void __cdecl d3_CleanupObjectAuxSlots(char*);
void __cdecl d3_ResetSkyDomeVertices(void*, int);
void __cdecl UpdateSceneLighting(unsigned char);

/* Inferred name; switches between hardware and software scene rendering. */
/* ADDRESS: GOLD 0x0043bb70 */
void __cdecl d3_SetHardwareRendering(int enabled)
{
    unsigned int old;
    unsigned char active;

    old = *(unsigned int*)0x633450 & 255;
    if (*(unsigned char*)0x63345c != 0 && enabled != 0) {
        active = *(unsigned char*)0x633451;
        *(unsigned char*)0x633450 = 1;
        if (active != 0) {
            d3_VisitSceneNodes(*(char**) &d3_ActiveScene, 0, 0x40, d3_CleanupObjectAuxSlots);
        }
        d3_ResetFloorTileCache();
        if (*(void**)0x633dd4 != 0) {
            d3_ResetSkyDomeVertices(*(void**)0x633dd4, 1);
        }
    } else {
        *(unsigned char*)0x633450 = 0;
    }
    if (old != (*(unsigned int*)0x633450 & 255) && *(unsigned char*)0x633451 != 0) {
        d3_InvalidateSceneRenderCache(0);
        d3_ReloadAllTextures(1, 0);
        UpdateSceneLighting(1);
    }
}
