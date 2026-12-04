#include "Develop/DieGildeAddOn/game/g_67fbb0.h"

extern int hst_HistoricalEntryCount;
extern Entry2c* hst_HistoricalOfficeEntries;
#include "Develop/DieGildeAddOn/game/game_data.h"


/* ADDRESS: GOLDTL 0x004adfe0 */
/* ADDRESS: GOLDDE 0x0049c320 */
void __cdecl gm_AdvanceHistoricalEntry(void)
{
	int i;

	for (i = 0; i < hst_HistoricalEntryCount; i++) {
		if (hst_HistoricalOfficeEntries[i].key == gm_NextHistoricalOfficeId) {
			gm_CurrentHistoricalOfficeId = gm_NextHistoricalOfficeId;
			if (i < hst_HistoricalEntryCount - 1)
				gm_NextHistoricalOfficeId = hst_HistoricalOfficeEntries[i + 1].key;
			else
				gm_NextHistoricalOfficeId = -1;
			return;
		}
	}
}
