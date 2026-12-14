/*
 * GOLDTL 0x4f6520 -- table-scan counter (real body; NOT the server
 * cm_ChkCutsceneReady body the import originally carried).
 *
 * Decoded from disasm: validates arg0 via gm_LookupEntityRecordById, indexes 0x7f4ca0 by
 * (arg2 & 0xffff) x540, scans rows [0x99f804, 0x9a3804) step 8, counts rows
 * whose key ([row-1] == [base+1]) and [0x9a3816 + FindStraftatIndexById([row])*0x2d]
 * == arg0, capped when count > 0x20.  Guard-first order (validation precedes
 * the 0x7f4ca0 lea chain) matches the target's sequential layout.
 */

#include "../command_internal.h"
#include "../../../Units/Error/error.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/evidence_link.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* Client crime-record counter; the server readiness function is separate. */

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
	row = (int*) ((char*)cm_CrimeEvidenceLinks + 4);
	do {
		if (*(row - 1) == key) {
			r = FindStraftatIndexById(*row);
			if (r != -1 && *(int*) ((char*)cm_CrimeRecords + 0x16 + r * 0x2d) == arg0) {
				count++;
				if (count > 0x20) {
					break;
				}
			}
		}
		row += 2;
	} while ((int) row < (int) ((char*)cm_CrimeEvidenceLinks + 0x4004));
	return count;
}
