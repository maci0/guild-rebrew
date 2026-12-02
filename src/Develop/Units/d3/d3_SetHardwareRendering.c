#include "Develop/Units/d3/client_scene_loader.h"

char __cdecl d3_VisitSceneNodes(char*, char*, unsigned int, void (__cdecl*)(char*));
void __cdecl d3_ResetFloorTileCache(void);
void __cdecl d3_InvalidateSceneRenderCache(unsigned char);

/* Inferred name; switches between hardware and software scene rendering. */
/* ADDRESS: GOLD 0x0043bb70 */
void __cdecl d3_SetHardwareRendering(int enabled)
{
    unsigned int old;

    old = *(unsigned int*)0x633450 & 255;
    if (*(unsigned char*)0x63345c != 0 && enabled != 0) {
        *(unsigned char*)0x633450 = 1;
        if (*(unsigned char*)0x633451 != 0) {
            d3_VisitSceneNodes(*(char**)0x5fb5b0, 0, 0x40, (void (__cdecl*)(char*))0x45ccc0);
        }
        d3_ResetFloorTileCache();
        if (*(void**)0x633dd4 != 0) {
            ((void (__cdecl*)(void*, int))0x45d680)(*(void**)0x633dd4, 1);
        }
    } else {
        *(unsigned char*)0x633450 = 0;
    }
    if (old != (*(unsigned int*)0x633450 & 255) && *(unsigned char*)0x633451 != 0) {
        d3_InvalidateSceneRenderCache(0);
        d3_ReloadAllTextures(1, 0);
        ((void (__cdecl*)(int))0x453890)(1);
    }
}
