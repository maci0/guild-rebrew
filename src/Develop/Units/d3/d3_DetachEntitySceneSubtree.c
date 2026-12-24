#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* d3_DetachEntitySceneSubtree -- notify the helper while a global handle is live. */

void d3_RemoveSubTreeFromCellTree(int, int);

/* ADDRESS: GOLDTL 0x005107f0 */
/* ADDRESS: GOLDDETL 0x004fb4c0 */
/* ADDRESS: GOLDDE 0x0050d350 */
void d3_DetachEntitySceneSubtree(int sceneSlotId)
{
	int handle;

	d3_ReleaseSceneSlotById(sceneSlotId);
	handle = *&d3_SceneCellTree;
	if (handle != 0) {
		d3_RemoveSubTreeFromCellTree(sceneSlotId, handle);
	}
}
