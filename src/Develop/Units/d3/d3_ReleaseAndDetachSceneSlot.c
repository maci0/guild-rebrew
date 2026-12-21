/* d3_ReleaseAndDetachSceneSlot -- d3_ReleaseSceneSlotById(a); if([0x6f1c28]) d3_RemoveSubTreeFromCellTree(a, [0x6f1c28]). */

extern int d3_SceneCellTree;

int d3_ReleaseSceneSlotById(int);
int d3_RemoveSubTreeFromCellTree(int, int);

/* ADDRESS: GOLDDE 0x0050d350 */
void d3_ReleaseAndDetachSceneSlot(int slotId)
{
	d3_ReleaseSceneSlotById(slotId);
	if (d3_SceneCellTree != 0) {
		d3_RemoveSubTreeFromCellTree(slotId, d3_SceneCellTree);
	}
}
