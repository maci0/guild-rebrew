/* SIZE 0x24 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef struct {
	int handle;
	int key;
	char pad[0x1c];
} Entry24;

/* ADDRESS: GOLDDETL 0x004a3770 */
/* ADDRESS: GOLDDE 0x004b5310 */
void d2_ShowMissionForEntity(int key)
{
	int i;
	int flags;

	flags = main_LoopFlags | 0x80;
	for (i = 0; i < 128; i++) {
		if (((Entry24*) gm_MissionJobs)[i].handle != 0 && ((Entry24*) gm_MissionJobs)[i].key == key) {
			d2_ShowMissionSpecDialog(((Entry24*) gm_MissionJobs)[i].handle, flags | 0x80);
		}
	}
}
