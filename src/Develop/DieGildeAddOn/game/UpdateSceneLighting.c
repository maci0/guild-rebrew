#include "Develop/Units/d3/client_lighting.h"

#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/ch_motion.h"
char d3_VisitSceneObjectsUntilStopped(char*, char*, unsigned int, char (*)(char*, void*), void*);
char d3_VisitSceneNodes(char*, char*, unsigned int, void (*)(char*));
char d3_FreeObjectLightNodes(char*, void*);
void d3_UpdateObjectLighting(char*);
void d3_RebuildFloorLightMask(int);
#else
void d3_UpdateFloorLighting(int);
#endif

/* The TL build ignores the flag; Gold has native flag-dependent work. */
/* ADDRESS: GOLDTL 0x00450a00 */
/* ADDRESS: GOLDDE 0x00446620 */
void UpdateSceneLighting(unsigned char flag)
{
    d3_SceneRenderLock++;
#if defined(REBREW_GOLD)
    LightingUpdateCount++;
    if (flag == 0) {
        if (d3_EditorModeEnabled == 0) {
            goto update_terrain;
        }
    } else if (flag > 1) {
        d3_VisitSceneNodes((char*)d3_ActiveScene, 0, 0x40, d3_UpdateObjectLighting);
        goto update_terrain;
    }
    d3_VisitSceneObjectsUntilStopped((char*)d3_ActiveScene, 0, 2, d3_FreeObjectLightNodes, 0);
    d3_LightingUpdatePending = 1;
update_terrain:
#endif
    if (d3_CurrentFloor != 0) {
#if defined(REBREW_GOLD)
        d3_RebuildFloorLightMask(d3_CurrentFloor);
#else
        d3_UpdateFloorLighting(d3_CurrentFloor);
#endif
    }
    d3_SceneRenderLock--;
}
