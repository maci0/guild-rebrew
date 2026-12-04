#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* d3_DetachEntitySceneSubtree — notify the helper while a global handle is live. */

void __cdecl d3_RemoveSubTreeFromCellTree(int, int);

/* ADDRESS: GOLDTL 0x005107f0 */
/* ADDRESS: GOLDDE 0x004fb4c0 */
void __cdecl d3_DetachEntitySceneSubtree(int a1)
{
	int handle;

	d3_ReleaseSceneSlotById(a1);
	handle = *&d3_SceneCellTree;
	if (handle != 0) {
		d3_RemoveSubTreeFromCellTree(a1, handle);
	}
}
