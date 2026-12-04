

/* Clear the mission table and report success. */

#include <string.h>
extern char gm_MissionJobs[];


/* ADDRESS: GOLDDE 0x004a1e50 */
int __cdecl gm_ClearMissionTable(void)
{
	memset((void*) gm_MissionJobs, 0, 0x1200);
	return 1;
}
