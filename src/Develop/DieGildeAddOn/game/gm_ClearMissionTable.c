/* Clear the mission table and report success. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
extern char gm_MissionJobs[];


/* ADDRESS: GOLDDE 0x004a1e50 */
int gm_ClearMissionTable(void)
{
	memset(gm_MissionJobs, 0, 0x1200);
	return 1;
}
