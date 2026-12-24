/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdio.h>
/* clang-format on */

extern int* d3_InteriorSupermap;

#ifdef REBREW_GOLD
void d3_InitFloorGeometryBuffers(int floor);
void d3_TraverseSceneObjects(int scene, int start, int mask, void* callback);
void d3_InflateObject(int object);
#else
void d3_RebuildFloorMeshes(int floor);
void d3_UniverseFloorInitNoop(int floor);
#endif
void d3sm_Rebuild(int map, int floor);

/* ADDRESS: GOLD 0x0043deb0 */
/* ADDRESS: GOLDDETL 0x004337f0 */
/* ADDRESS: GOLDDE 0x0043deb0 */
char d3_InitUniverse(int flags)
{
	char buffer[0x100];

	sprintf(
		buffer,
		"iu %i %s (%i df: %i) -> %i",
		d3_CurrentTick,
		d3_ActiveScene,
		d3_CurrentContextIndex,
		d3_UniverseStateFlags,
		flags
	);
#ifdef REBREW_GOLD
	if ((flags & 2) != 0 && d3_CurrentFloor != 0) {
		d3_InitFloorGeometryBuffers(d3_CurrentFloor);
	}
	if ((flags & 1) != 0) {
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1ff, (void*) d3_InflateObject);
	}
#else
	if (d3_CurrentFloor != 0) {
		d3_RebuildFloorMeshes(d3_CurrentFloor);
		if ((flags & 2) != 0) {
			d3_UniverseFloorInitNoop(d3_CurrentFloor);
		}
	}
#endif
	d3_UniverseStateFlags = ~flags & 3;
	if (d3_UniverseStateFlags == 0 && d3_InteriorSupermap != 0 && d3_CurrentFloor == 0) {
		d3sm_Rebuild((int) d3_InteriorSupermap, 0);
	}
	return 1;
}
