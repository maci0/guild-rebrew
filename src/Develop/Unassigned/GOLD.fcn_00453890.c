/* Basic project types (local copies; the project headers are not on the
 * include path for this translation unit). */
typedef unsigned int   uint;
typedef unsigned char  byte;

/* Incomplete declaration so the floor pointer can be cast without
 * pulling in the full layout (only the pointer is needed here). */
typedef struct D3_FLOOR_GOLD D3_FLOOR_GOLD;

/* Project globals (same names/types as the project headers declare them). */
extern int            d3_SceneRenderLock;       /* 0x00633b04 */
extern int            LightingUpdateCount;      /* 0x00633b10 */
extern char           d3_EditorModeEnabled;     /* 0x00633438 */
extern int            d3_ActiveScene;           /* 0x005fb5b0 */
extern unsigned char  d3_LightingUpdatePending; /* 0x00633b14 */
extern int            d3_CurrentFloor;          /* 0x00633738 */

/* Callees (exact project declarations). */
extern char __cdecl d3_VisitSceneObjectsUntilStopped(char * scene, char * node,
                                                     unsigned int flags,
                                                     char (*callback)(char *, void *),
                                                     void * context);
extern char __cdecl d3_VisitSceneNodes(char * scene, char * node,
                                       unsigned int flags,
                                       void (*callback)(char *));
extern void __cdecl d3_RebuildFloorLightMask(D3_FLOOR_GOLD * self);

/* Scene walk callbacks referenced by the two visitor calls. */
extern char __cdecl d3_FreeObjectLightNodes(char * node, void * context);
extern void __cdecl d3_UpdateObjectLighting(char * node);
/* ADDRESS: GOLD 0x00453890 */
void __cdecl fcn_00453890(byte mode)
{
    d3_SceneRenderLock = d3_SceneRenderLock + 1;
    LightingUpdateCount = LightingUpdateCount + 1;

    if (mode == 0)
    {
        if (d3_EditorModeEnabled == 0)
        {
            goto lDone;
        }
    }
    else if (mode > 1)
    {
        d3_VisitSceneNodes((char *) d3_ActiveScene, (char *) 0, 0x40,
                           d3_UpdateObjectLighting);
        goto lDone;
    }

    d3_VisitSceneObjectsUntilStopped((char *) d3_ActiveScene, (char *) 0, 2,
                                     d3_FreeObjectLightNodes, (void *) 0);
    d3_LightingUpdatePending = 1;

lDone:
    if (d3_CurrentFloor != 0)
    {
        d3_RebuildFloorLightMask((D3_FLOOR_GOLD *) d3_CurrentFloor);
    }

    d3_SceneRenderLock = d3_SceneRenderLock - 1;
    return;
}
