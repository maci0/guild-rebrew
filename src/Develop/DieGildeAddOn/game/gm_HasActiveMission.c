#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x004a1f70 */
/* ADDRESS: GOLDDE 0x004b3b10 */
int gm_HasActiveMission(int key)
{
	int p;

	for (p = (int) gm_MissionJobs + 4; p < (int) gm_MissionJobs + 0x1204; p += 0x24) {
		if (*(int*) (p - 4) != 0) {
			if (*(int*) p == key) {
				return 1;
			}
		}
	}
	return 0;
}
