extern int d3_ActiveScene;
#include "Develop/DieGildeAddOn/game/game_data.h"


void d3_TraverseSceneObjects(int, int, int, void (*)(void));
void d3_MarkSceneObjectForQuadtree(void);
void d3_FreeQuadtreeNode(int);
int d3_BuildSceneQuadtree(int, int, int, int);

/* ADDRESS: GOLDDE 0x004ffa30 */
/* ADDRESS: GOLD 0x00511870 */
void d3_RebuildSceneQuadtree(void)
{
	if (g_773dd8) {
		d3_FreeQuadtreeNode(g_773dd8);
		g_773dd8 = 0;
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x40, d3_MarkSceneObjectForQuadtree);
	g_773dd8 = d3_BuildSceneQuadtree(0, 0x40, 8, 7);
}
