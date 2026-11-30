

/* Clear the mission table and report success. */

#include <string.h>

#if defined(REBREW_GOLDDE)
#define MISSION_TABLE_VA 0xfae4e0
#else
#define MISSION_TABLE_VA 0x10069a0
#endif

/* ADDRESS: GOLDDE 0x004a1e50 */
int __cdecl gm_ClearMissionTable(void)
{
	memset((void*) MISSION_TABLE_VA, 0, 0x1200);
	return 1;
}
