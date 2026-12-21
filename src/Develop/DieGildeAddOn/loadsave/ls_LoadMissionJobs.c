extern signed char gm_SelectedMissionIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct {
	int mission_id;
	int entity_id;
	char st[0xe];
	char pad16[2];
	int f18;
	int f1c;
	char condition_satisfied;
	char pad21[3];
} rec24;
/* SIZE 0x24 */

#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLD 0x004b63b0 */
/* ADDRESS: GOLDTL 0x004b6580 */
/* ADDRESS: GOLDDETL 0x004a4810 */
/* ADDRESS: GOLDDE 0x004b63b0 */
int ls_LoadMissionJobs(void* stream)
{
	int jobIndex;

	if (stream == 0) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&(*(char*) &gm_SelectedMissionIndex), 1, 1, stream)) {
		return 0;
	}
	for (jobIndex = 0; jobIndex < 128; jobIndex++) {
		if (!ls_ReadVfsDataChecked(&((rec24*) gm_MissionJobs)[jobIndex].mission_id, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&((rec24*) gm_MissionJobs)[jobIndex].entity_id, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(((rec24*) gm_MissionJobs)[jobIndex].st, 0xe, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&((rec24*) gm_MissionJobs)[jobIndex].f18, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&((rec24*) gm_MissionJobs)[jobIndex].f1c, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&((rec24*) gm_MissionJobs)[jobIndex].condition_satisfied, 1, 1, stream)) {
			return 0;
		}
	}
	return 1;
}
