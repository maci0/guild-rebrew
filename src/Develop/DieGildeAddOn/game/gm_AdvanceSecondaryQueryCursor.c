#include "Develop/DieGildeAddOn/game/hst_historical_entry.h"
extern HST_HISTORICAL_ENTRY* hst_HistoricalRulerEntries;
extern int gm_CurrentHistoricalRulerId;
extern int gm_NextHistoricalRulerId;
extern int hst_HistoricalRulerEntryCount;

/* ADDRESS: GOLD 0x004ade60 */
/* ADDRESS: GOLDDE 0x004ade60 */
void gm_AdvanceSecondaryQueryCursor(void)
{
	int i;
	int count;
	int* base;
	int* p;
	int selected;
	count = hst_HistoricalRulerEntryCount;
	i = 0;
	if (count > 0) {
		base = (int*) hst_HistoricalRulerEntries;
		selected = gm_NextHistoricalRulerId;
		p = base;
		do {
			if (*p == selected) {
				gm_CurrentHistoricalRulerId = selected;
				if (i < count - 1) {
					gm_NextHistoricalRulerId = base[(i + 1) * 11];
				}
				else {
					gm_NextHistoricalRulerId = -1;
				}
				return;
			}
			i++;
			p += 11;
		} while (i < count);
	}
}
