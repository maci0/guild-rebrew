extern int d3_ActiveScene;
#include "Develop/DieGildeAddOn/game/game_data.h"


void __cdecl d3_TraverseSceneObjects(int, int, int, void (__cdecl*)(void));
void __cdecl d3_MarkSceneObjectForQuadtree(void);
void __cdecl d3_FreeQuadtreeNode(int);
int __cdecl d3_BuildSceneQuadtree(int, int, int, int);

/* ADDRESS: GOLDDE 0x004ffa30 */
/* ADDRESS: GOLD 0x00511870 */
void __cdecl d3_RebuildSceneQuadtree(void)
{
	if (d3_SceneCellTree) {
		d3_FreeQuadtreeNode(d3_SceneCellTree);
		d3_SceneCellTree = 0;
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x40, d3_MarkSceneObjectForQuadtree);
	d3_SceneCellTree = d3_BuildSceneQuadtree(0, 0x40, 8, 7);
}
