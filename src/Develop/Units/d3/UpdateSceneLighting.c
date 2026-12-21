#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/client_lighting.h"

void d3_UpdateFloorLighting(int);

/* The TL build ignores the flag; Gold has native flag-dependent work. */
/* ADDRESS: GOLDTL 0x00450a00 */
/* ADDRESS: GOLDDETL 0x00446620 */
void UpdateSceneLighting(unsigned char flag)
{
	d3_SceneRenderLock++;
	if (d3_CurrentFloor != 0) {
		d3_UpdateFloorLighting(d3_CurrentFloor);
	}
	d3_SceneRenderLock--;
}
#else
typedef unsigned char byte;

typedef struct D3_FLOOR_GOLD D3_FLOOR_GOLD;

extern int d3_SceneRenderLock;
extern int LightingUpdateCount;
extern char d3_EditorModeEnabled;
extern int d3_ActiveScene;
extern unsigned char d3_LightingUpdatePending;
extern int d3_CurrentFloor;

extern char d3_VisitSceneObjectsUntilStopped(
	char* scene,
	char* node,
	unsigned int flags,
	char (*callback)(char*, void*),
	void* context
);
extern char d3_VisitSceneNodes(char* scene, char* node, unsigned int flags, void (*callback)(char*));
extern void d3_RebuildFloorLightMask(D3_FLOOR_GOLD* self);
extern char d3_FreeObjectLightNodes(char* node, void* context);
extern void d3_UpdateObjectLighting(char* node);

/* ADDRESS: GOLD 0x00453890 */
/* ADDRESS: GOLDDE 0x004538a0 */
void d3_UpdateSceneLighting(byte mode)
{
	d3_SceneRenderLock = d3_SceneRenderLock + 1;
	LightingUpdateCount = LightingUpdateCount + 1;

	if (mode == 0) {
		if (d3_EditorModeEnabled == 0) {
			goto lDone;
		}
	}
	else if (mode > 1) {
		d3_VisitSceneNodes((char*) d3_ActiveScene, (char*) 0, 0x40, d3_UpdateObjectLighting);
		goto lDone;
	}

	d3_VisitSceneObjectsUntilStopped((char*) d3_ActiveScene, (char*) 0, 2, d3_FreeObjectLightNodes, (void*) 0);
	d3_LightingUpdatePending = 1;

lDone:
	if (d3_CurrentFloor != 0) {
		d3_RebuildFloorLightMask((D3_FLOOR_GOLD*) d3_CurrentFloor);
	}

	d3_SceneRenderLock = d3_SceneRenderLock - 1;
	return;
}
#endif
