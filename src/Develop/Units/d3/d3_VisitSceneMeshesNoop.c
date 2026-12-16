#include "Develop/DieGildeAddOn/game/game_data.h"
void d3_MeshVisitNoopCallback(void);

void d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);

void d3_VisitSceneMeshesNoop(void)
{
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x40, (int) d3_MeshVisitNoopCallback, 0);
}
