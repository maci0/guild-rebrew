#include "Develop/Units/d3/client_scene_loader.h"
void __cdecl d3_ClearObjectOverlayCoords(char*);
extern int d3_ActiveScene;

char __cdecl d3_VisitSceneNodes(char*, char*, unsigned int, void (__cdecl*)(char*));
void __cdecl d3_SetFloorTextureMode(unsigned char);
void __cdecl d3_SetFloorTextureResolution(unsigned int);
void __cdecl d3_ResetFloorTileCache(void);

/* Inferred name; sets floor texture options, filtering and texture detail. */
/* ADDRESS: GOLD 0x0043c4e0 */
void __cdecl d3_SetTextureQuality(int floorMode, unsigned int resolution, unsigned char detail, unsigned char filtering, SCENE_PROGRESS progress)
{
    unsigned char flags;

    flags = *(unsigned char*)0xfe7671;
    if ((flags & 7) != filtering || *(unsigned char*)0x63342c != detail) {
        *(unsigned char*)0xfe7671 = flags ^ ((flags ^ filtering) & 7);
        d3_VisitSceneNodes(*(char**) &d3_ActiveScene, 0, 0xc0, (void (__cdecl*)(char*))d3_ClearObjectOverlayCoords);
    }
    d3_SetFloorTextureMode(floorMode);
    d3_SetFloorTextureResolution(resolution & 255);
    if (*(unsigned char*)0x63342c != detail) {
        d3_ResetFloorTileCache();
        *(unsigned char*)0x63342c = detail;
        d3_ReloadAllTextures(1, progress);
    }
}
