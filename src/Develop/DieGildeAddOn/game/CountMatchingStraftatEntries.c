#include "../../Units/Error/error.h"
#include "../command/command_internal.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/evidence_link.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x004e2300 */
/* ADDRESS: GOLDDE 0x004f4130 */
int CountMatchingStraftatEntries(int entity_id, int player_slot)
{
	int count;
	int* base;
	int key;
	int* row;
	int r;

	count = 0;
	if (gm_LookupEntityRecordById(entity_id) == 0) {
		return 0;
	}
	base = (int*) (gm_EntitySlotTable + (player_slot & 0xffff) * 540);
	if (base == 0) {
		return 0;
	}
	key = base[1];
	row = (int*) ((char*) cm_CrimeEvidenceLinks + 4);
	do {
		if (*(row - 1) == key) {
			r = FindStraftatIndexById(*row);
			if (r != -1 && *(int*) ((char*) cm_CrimeRecords + 0x16 + r * 0x2d) == entity_id) {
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
