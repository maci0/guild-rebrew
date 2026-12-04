#include "Develop/DieGildeAddOn/game/g_67fbb0.h"

extern int hst_HistoricalRulerEntryCount;
extern Entry2c* hst_HistoricalRulerEntries;
#include "Develop/DieGildeAddOn/game/game_data.h"


/* ADDRESS: GOLDTL 0x004adf80 */
/* ADDRESS: GOLDDE 0x0049c2c0 */
void __cdecl gm_AdvanceRulerHistoricalEntry(void)
{
	int i;

	for (i = 0; i < hst_HistoricalRulerEntryCount; i++) {
		if (hst_HistoricalRulerEntries[i].key == gm_NextHistoricalRulerId) {
			gm_CurrentHistoricalRulerId = gm_NextHistoricalRulerId;
			if (i < hst_HistoricalRulerEntryCount - 1)
				gm_NextHistoricalRulerId = hst_HistoricalRulerEntries[i + 1].key;
			else
				gm_NextHistoricalRulerId = -1;
			return;
		}
	}
}
