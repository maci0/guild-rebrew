/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int sprintf(char*, const char*, ...);
#ifdef REBREW_GOLD
void d3_ReleaseFloorGeometryBuffers(int p);
char d3_TraverseSceneObjects(char*, char*, unsigned int, void*);
void d3_FreeObjectInflatedBanks(char* object);
#else
void d3_UniverseCleanupNoop(int);
void d3_ReleaseTerrainSurfaces(int);
#endif

/* ADDRESS: GOLDDETL 0x00433780 */
/* ADDRESS: GOLD 0x0043db30 */
/* ADDRESS: GOLDDE 0x0043db30 */
char d3_DeinitUniverse(int flags)
{
	char buf[0x100];

	sprintf(
		buf,
		"du %i %s (%i df: %i) -> %i",
		d3_CurrentTick,
		d3_ActiveScene,
		d3_CurrentContextIndex,
		d3_UniverseStateFlags,
		flags
	);
#ifdef REBREW_GOLD
	if ((flags & 2) != 0 && d3_CurrentFloor != 0) {
		d3_ReleaseFloorGeometryBuffers(d3_CurrentFloor);
	}
	if ((flags & 1) != 0) {
		d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 0x1ff, (void*) d3_FreeObjectInflatedBanks);
	}
#else
	if (d3_CurrentFloor != 0) {
		if ((flags & 2) != 0) {
			d3_UniverseCleanupNoop(d3_CurrentFloor);
		}
		d3_ReleaseTerrainSurfaces(d3_CurrentFloor);
	}
#endif
	d3_UniverseStateFlags = flags;
	return 1;
}
