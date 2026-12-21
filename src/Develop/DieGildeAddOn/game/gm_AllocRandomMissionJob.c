/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void* gm_AllocMissionJob(int entityId, int missionId);

/* ADDRESS: GOLD 0x004b3c10 */
/* ADDRESS: GOLDTL 0x004b3d80 */
/* ADDRESS: GOLDDETL 0x004a2070 */
/* ADDRESS: GOLDDE 0x004b3c10 */
int gm_AllocRandomMissionJob(int a, int b, int c)
{
	return gm_AllocMissionJob(a, gm_PickRandomMissionEntry(b), c);
}
