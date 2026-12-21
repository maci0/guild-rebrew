/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int FindSlotEntryFiltered(int*, int, int, void*, int);

/* ADDRESS: GOLDDETL 0x004ddad0 */
/* ADDRESS: GOLDDE 0x004ef900 */
int gv_LookupWorkerSlot(int a1, int* a2)
{
	if (a2 == 0 || *a2 == -1) {
		return 0;
	}
	return FindSlotEntryFiltered(a2, a1, 0, (void*) gm_MatchSlotEntryId, 0xff);
}
