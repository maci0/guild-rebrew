/* clang-format off */
#include "gm_mission_spec.h"
/* clang-format on */

static const int gm_MissionSpecCount = 48;

/* ADDRESS: GOLDTL 0x004b3ce0 */
/* ADDRESS: GOLD 0x004b3b70 */
/* ADDRESS: GOLDDETL 0x004a1fd0 */
/* ADDRESS: GOLDDE 0x004b3b70 */
int* gm_FindNextMissionSpec(int key, int* previous)
{
	int i;
	GM_MISSION_SPEC* spec;

	if (previous == 0) {
		for (i = 0; i < gm_MissionSpecCount; i++) {
			if (gm_MissionSpecs[i].key == key) {
				return (int*) &gm_MissionSpecs[i];
			}
		}
		return 0;
	}
	spec = (GM_MISSION_SPEC*) previous;
	if (spec >= &gm_MissionSpecs[gm_MissionSpecCount - 1]) {
		return 0;
	}
	for (spec++; spec <= &gm_MissionSpecs[gm_MissionSpecCount - 1]; spec++) {
		if (spec->key == key) {
			return (int*) spec;
		}
	}
	return 0;
}
