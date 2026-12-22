#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_FreeQuadtreeNode(int* n);
char d3_CollectActiveMeshObjects(void* p, int* n);
#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int mask, char (*fn)(void*, int*), int* arg);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
void d3_SplitQuadtreeNode(unsigned int* node, unsigned int splitLimit, unsigned int depth, unsigned int maxDepth);

/* ADDRESS: GOLD 0x004587a0 */
/* ADDRESS: GOLDTL 0x004550e0 */
/* ADDRESS: GOLDDETL 0x0044a990 */
/* ADDRESS: GOLDDE 0x004587b0 */
void d3_PopulateQuadtreeNode(int a1, int* n)
{
	int i;

	if (n != 0) {
		for (i = 0; i < 4; i++) {
			d3_FreeQuadtreeNode((int*) n[i]);
		}
		d3_VisitSceneObjects(d3_ActiveScene, a1, n[0x11] | 0x200, d3_CollectActiveMeshObjects, n);
		d3_SplitQuadtreeNode((unsigned int*) n, n[0xd], 1, n[0xe]);
	}
}
