#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

extern char g_63345c;
extern int d3_ActiveSky;
extern char d3_Initialized;

char d3_VisitSceneNodes(char*, char*, unsigned int, void (*)(char*));
void d3_ResetFloorTileCache(void);
void d3_InvalidateSceneRenderCache(unsigned char);
void d3_CleanupObjectAuxSlots(char*);
void d3_ResetSkyDomeVertices(char*, char);
void UpdateSceneLighting(unsigned char);

/* Inferred name; switches between hardware and software scene rendering. */
/* ADDRESS: GOLD 0x0043bb70 */
void d3_SetHardwareRendering(int enabled)
{
    unsigned int old;
    unsigned char active;

    old = *(unsigned int*)0x633450 & 255;
    if (g_63345c != 0 && enabled != 0) {
        active = d3_Initialized;
        *(unsigned char*)0x633450 = 1;
        if (active != 0) {
            d3_VisitSceneNodes(*(char**) &d3_ActiveScene, 0, 0x40, d3_CleanupObjectAuxSlots);
        }
        d3_ResetFloorTileCache();
        if (d3_ActiveSky != 0) {
            d3_ResetSkyDomeVertices((char*)d3_ActiveSky, 1);
        }
    } else {
        *(unsigned char*)0x633450 = 0;
    }
    if (old != (*(unsigned int*)0x633450 & 255) && d3_Initialized != 0) {
        d3_InvalidateSceneRenderCache(0);
        d3_ReloadAllTextures(1, 0);
        UpdateSceneLighting(1);
    }
}
