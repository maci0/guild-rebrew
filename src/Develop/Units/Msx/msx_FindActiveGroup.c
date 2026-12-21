#include "Develop/Units/Msx/id_group.h"

/* ADDRESS: GOLD 0x004c1f90 */
/* ADDRESS: GOLDTL 0x004c27f0 */
/* ADDRESS: GOLDDETL 0x004b0310 */
/* ADDRESS: GOLDDE 0x004c1f90 */
int msx_FindActiveGroup(void)
{
	int group_index;
	int first_group_id;
	char* group_record;

	group_index = 0;
	group_record = (char*) msx_LocationTrackGroups;
	do {
		if (group_record[0x112] != 0) {
			return group_index;
		}
		first_group_id = *(int*) group_record;
		group_index++;
		group_record += 0x114;
	} while (first_group_id != 0);
	return -1;
}
