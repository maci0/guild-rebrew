#include "Develop/DieGildeAddOn/game/game_data.h"
extern int* d3_InteriorSupermap;
extern char str_iu_universe_fmt[];

int __cdecl sprintf(char*, char*, ...);
void __cdecl d3_RebuildFloorMeshes(int);
void __cdecl d3_UniverseFloorInitNoop(int);
void __cdecl d3sm_Rebuild(int, int);

/* ADDRESS: GOLDDE 0x004337f0 */
char __cdecl d3_InitUniverse(int flags)
{
	char buf[0x100];

	sprintf(buf, str_iu_universe_fmt, d3_CurrentTick, d3_ActiveScene, d3_CurrentContextIndex, d3_UniverseStateFlags, flags);
	if (d3_CurrentFloor != 0) {
		d3_RebuildFloorMeshes(d3_CurrentFloor);
		if ((flags & 2) != 0) {
			d3_UniverseFloorInitNoop(d3_CurrentFloor);
		}
	}
	d3_UniverseStateFlags = ~flags & 3;
	if (d3_UniverseStateFlags == 0 && (*(int*)&d3_InteriorSupermap) != 0 && d3_CurrentFloor == 0) {
		d3sm_Rebuild((*(int*)&d3_InteriorSupermap), 0);
	}
	return 1;
}
