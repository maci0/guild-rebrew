/*
 * Counts evidence rows matching arg0 in the slot for arg2.
 * Validates arg0 first, then scans [0x99f804, 0x9a3804) step 8.
 */

#include "../../../Units/Error/error.h"
#include "../command_internal.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/evidence_link.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDE 0x004e2300 */
int CountMatchingStraftatEntries(int arg0, int arg2)
{
	int count;
	int* base;
	int key;
	int* row;
	int r;

	count = 0;
	if (gm_LookupEntityRecordById(arg0) == 0) {
		return 0;
	}
	base = (int*) (gm_EntitySlotTable + (arg2 & 0xffff) * 540);
	if (base == 0) {
		return 0;
	}
	key = base[1];
	row = (int*) ((char*) cm_CrimeEvidenceLinks + 4);
	do {
		if (*(row - 1) == key) {
			r = FindStraftatIndexById(*row);
			if (r != -1 && *(int*) ((char*) cm_CrimeRecords + 0x16 + r * 0x2d) == arg0) {
				count++;
				if (count > 0x20) {
					break;
				}
			}
		}
		row += 2;
	} while ((int) row < (int) ((char*) cm_CrimeEvidenceLinks + 0x4004));
	return count;
}
