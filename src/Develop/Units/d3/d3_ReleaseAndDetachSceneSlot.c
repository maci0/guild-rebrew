
/* d3_ReleaseAndDetachSceneSlot -- d3_ReleaseSceneSlotById(a); if([0x6f1c28]) d3_RemoveSubTreeFromCellTree(a, [0x6f1c28]). */

int d3_ReleaseSceneSlotById(int);
int d3_RemoveSubTreeFromCellTree(int, int);

void d3_ReleaseAndDetachSceneSlot(int slotId)
{
	d3_ReleaseSceneSlotById(slotId);
	if (*(int*) 0x6f1c28 != 0) {
		d3_RemoveSubTreeFromCellTree(slotId, *(int*) 0x6f1c28);
	}
}
