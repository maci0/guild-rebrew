/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d3_TraverseSceneObjects(int, int, int, void (*)(void));
void d3_FreeQuadtreeNode(int);
int d3_BuildSceneQuadtree(int, int, int, int);
/* clang-format off */
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004ff8a0 */
/* ADDRESS: GOLD 0x005116e0 */
/* ADDRESS: GOLDDE 0x005116b0 */
void d3_RebuildSceneQuadtreeAndLighting(void)
{
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, (void (*)(void)) d3_ReparentFackelLights);
	if (d3_SceneCellTree) {
		d3_FreeQuadtreeNode(d3_SceneCellTree);
		d3_SceneCellTree = d3_BuildSceneQuadtree(0, 0x40, 8, 7);
	}
	UpdateSceneLighting(1);
}
