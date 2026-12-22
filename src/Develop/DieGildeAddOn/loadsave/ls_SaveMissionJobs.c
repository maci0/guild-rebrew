/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern signed char gm_SelectedMissionIndex;
typedef struct {
	int f0;
	int f4;
	char st[0xe];
	char pad16[2];
	int f18;
	int f1c;
	char f20;
	char pad21[3];
} rec24;
/* SIZE 0x24 */

unsigned int vfs_fwrite(void* buf, int size, int count, char* stream);

/* ADDRESS: GOLDTL 0x004b64b0 */
/* ADDRESS: GOLDDETL 0x004a4740 */
/* ADDRESS: GOLDDE 0x004b62e0 */
/* ADDRESS: GOLD 0x004b62e0 */
int ls_SaveMissionJobs(char* file)
{
	int i;

	if (!file) {
		return 0;
	}
	if (vfs_fwrite(&gm_SelectedMissionIndex, 1, 1, file) == -1) {
		return 0;
	}
	for (i = 0; i < 128; i++) {
		if (vfs_fwrite(&((rec24*) gm_MissionJobs)[i].f0, 4, 1, file) == -1) {
			return 0;
		}
		if (vfs_fwrite(&((rec24*) gm_MissionJobs)[i].f4, 4, 1, file) == -1) {
			return 0;
		}
		if (vfs_fwrite(((rec24*) gm_MissionJobs)[i].st, 0xe, 1, file) == -1) {
			return 0;
		}
		if (vfs_fwrite(&((rec24*) gm_MissionJobs)[i].f18, 4, 1, file) == -1) {
			return 0;
		}
		if (vfs_fwrite(&((rec24*) gm_MissionJobs)[i].f1c, 4, 1, file) == -1) {
			return 0;
		}
		if (vfs_fwrite(&((rec24*) gm_MissionJobs)[i].f20, 1, 1, file) == -1) {
			return 0;
		}
	}
	return 1;
}
