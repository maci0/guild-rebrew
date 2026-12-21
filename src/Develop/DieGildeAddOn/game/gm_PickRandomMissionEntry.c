/* clang-format off */
#include "gm_mission_spec.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004b3db0 */
/* ADDRESS: GOLDDETL 0x004a20a0 */
/* ADDRESS: GOLDDE 0x004b3c40 */
int gm_PickRandomMissionEntry(int key)
{
	int n;
	int pick;
	int i;
	int seen;

	n = gm_CountMissionEntriesByKey(key);
	if (n > 0) {
		pick = gm_MissionRandomMod(n);
		for (i = 0, seen = 0; i < 48; i++) {
			if (gm_MissionSpecs[i].key == key) {
				seen++;
			}
			if (seen > pick) {
				return gm_MissionSpecs[i].f0;
			}
		}
	}
	return 0xff;
}
