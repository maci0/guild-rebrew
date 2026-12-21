/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* gm_ClearMissionJobs: zero 0x1200 bytes at g_10069a0; return 1. */
/* (GOLDTL 0x10069a0 / GOLD 0xf82320.) */

/* clang-format off */
#include <string.h>
/* clang-format on */

/* ADDRESS: GOLDDE 0x004b39f0 */
int gm_ClearMissionJobs(void)
{
	memset(gm_MissionJobs, 0, 0x1200);
	return 1;
}
