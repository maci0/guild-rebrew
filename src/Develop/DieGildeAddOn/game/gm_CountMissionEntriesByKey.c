#include "gm_mission_spec.h"

/* ADDRESS: GOLD 0x004b3b40 */
/* ADDRESS: GOLDTL 0x004b3cb0 */
/* ADDRESS: GOLDDETL 0x004a1fa0 */
/* ADDRESS: GOLDDE 0x004b3b40 */
int gm_CountMissionEntriesByKey(int key)
{
	int count;
	int p;

	if (key < 0 || key > 5) {
		return -1;
	}
	count = 0;
	for (p = (int) &gm_MissionSpecs[0].key; p < (int) &gm_MissionSpecs[0].key + 0x540; p += 0x1c) {
		if (*(int*) p == key) {
			count++;
		}
	}
	return count;
}
