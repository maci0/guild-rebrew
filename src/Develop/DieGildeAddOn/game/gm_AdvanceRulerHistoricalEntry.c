/* clang-format off */
#include "Develop/DieGildeAddOn/game/hst_historical_entry.h"
/* clang-format on */

extern HST_HISTORICAL_ENTRY* hst_HistoricalRulerEntries;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004adf80 */
/* ADDRESS: GOLDDETL 0x0049c2c0 */
/* ADDRESS: GOLD 0x004ade60 */
/* ADDRESS: GOLDDE 0x004ade60 */
void gm_AdvanceRulerHistoricalEntry(void)
{
	int i;

	for (i = 0; i < hst_HistoricalRulerEntryCount; i++) {
		if (hst_HistoricalRulerEntries[i].key == gm_NextHistoricalRulerId) {
			gm_CurrentHistoricalRulerId = gm_NextHistoricalRulerId;
			if (i < hst_HistoricalRulerEntryCount - 1) {
				gm_NextHistoricalRulerId = hst_HistoricalRulerEntries[i + 1].key;
			}
			else {
				gm_NextHistoricalRulerId = -1;
			}
			return;
		}
	}
}
