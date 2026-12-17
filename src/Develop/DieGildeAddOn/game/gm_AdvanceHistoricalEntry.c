/* clang-format off */
#include "Develop/DieGildeAddOn/game/hst_historical_entry.h"
/* clang-format on */

extern int hst_HistoricalEntryCount;
extern HST_HISTORICAL_ENTRY* hst_HistoricalOfficeEntries;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004adfe0 */
/* ADDRESS: GOLDDETL 0x0049c320 */
void gm_AdvanceHistoricalEntry(void)
{
	int i;

	for (i = 0; i < hst_HistoricalEntryCount; i++) {
		if (hst_HistoricalOfficeEntries[i].key == gm_NextHistoricalOfficeId) {
			gm_CurrentHistoricalOfficeId = gm_NextHistoricalOfficeId;
			if (i < hst_HistoricalEntryCount - 1) {
				gm_NextHistoricalOfficeId = hst_HistoricalOfficeEntries[i + 1].key;
			}
			else {
				gm_NextHistoricalOfficeId = -1;
			}
			return;
		}
	}
}
