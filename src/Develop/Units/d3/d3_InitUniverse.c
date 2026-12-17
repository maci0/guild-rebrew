/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int* d3_InteriorSupermap;
extern char str_iu_universe_fmt[];

int sprintf(char*, const char*, ...);
void d3_RebuildFloorMeshes(int);
void d3_UniverseFloorInitNoop(int);
void d3sm_Rebuild(int, int);

/* ADDRESS: GOLDDETL 0x004337f0 */
char d3_InitUniverse(int flags)
{
	char buf[0x100];

	sprintf(
		buf,
		str_iu_universe_fmt,
		d3_CurrentTick,
		d3_ActiveScene,
		d3_CurrentContextIndex,
		d3_UniverseStateFlags,
		flags
	);
	if (d3_CurrentFloor != 0) {
		d3_RebuildFloorMeshes(d3_CurrentFloor);
		if ((flags & 2) != 0) {
			d3_UniverseFloorInitNoop(d3_CurrentFloor);
		}
	}
	d3_UniverseStateFlags = ~flags & 3;
	if (d3_UniverseStateFlags == 0 && (*(int*) &d3_InteriorSupermap) != 0 && d3_CurrentFloor == 0) {
		d3sm_Rebuild((*(int*) &d3_InteriorSupermap), 0);
	}
	return 1;
}
