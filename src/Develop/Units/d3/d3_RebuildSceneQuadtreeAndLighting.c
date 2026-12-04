extern int d3_ActiveScene;
#include "Develop/DieGildeAddOn/game/game_data.h"


void __cdecl d3_TraverseSceneObjects(int, int, int, void (__cdecl*)(void));
void __cdecl d3_FreeQuadtreeNode(int);
int __cdecl d3_BuildSceneQuadtree(int, int, int, int);
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDDE 0x004ff8a0 */
/* ADDRESS: GOLD 0x005116e0 */
void __cdecl d3_RebuildSceneQuadtreeAndLighting(void)
{
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, d3_ReparentFackelLights);
	if (d3_SceneCellTree) {
		d3_FreeQuadtreeNode(d3_SceneCellTree);
		d3_SceneCellTree = d3_BuildSceneQuadtree(0, 0x40, 8, 7);
	}
	UpdateSceneLighting(1);
}
