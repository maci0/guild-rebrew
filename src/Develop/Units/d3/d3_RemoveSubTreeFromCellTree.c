#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);
char d3_RemoveObjectFromCellTree(char*, char*);

/* ADDRESS: GOLDDE 0x0044a960 */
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
