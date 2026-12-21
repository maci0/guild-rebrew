#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_TraverseSceneObjects(int, int, int, void (*)(void));
void d3_MarkSceneObjectForQuadtree(void);
void d3_FreeQuadtreeNode(int);
int d3_BuildSceneQuadtree(int, int, int, int);

/* ADDRESS: GOLDDETL 0x004ffa30 */
/* ADDRESS: GOLD 0x00511870 */
/* ADDRESS: GOLDTL 0x00514fc0 */
/* ADDRESS: GOLDDE 0x00511840 */
void d3_RebuildSceneQuadtree(void)
{
	if (d3_SceneCellTree) {
		d3_FreeQuadtreeNode(d3_SceneCellTree);
		d3_SceneCellTree = 0;
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x40, d3_MarkSceneObjectForQuadtree);
	d3_SceneCellTree = d3_BuildSceneQuadtree(0, 0x40, 8, 7);
}
