#include "Develop/DieGildeAddOn/game/game_data.h"

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
char d3_RemoveObjectFromCellTree(char*, char*);

/* ADDRESS: GOLDDETL 0x0044a960 */
/* ADDRESS: GOLDDE 0x00458780 */
void d3_RemoveSubTreeFromCellTree(int node, int* cellTree)
{
	if (cellTree == 0) {
		return;
	}
	if (node == 0) {
		return;
	}
	d3_VisitSceneObjects(
		d3_ActiveScene,
		node,
		cellTree[0x44 / 4] | 0x280,
		(int) d3_RemoveObjectFromCellTree,
		(int) cellTree
	);
}
