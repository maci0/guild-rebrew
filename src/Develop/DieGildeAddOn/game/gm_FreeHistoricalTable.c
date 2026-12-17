/* clang-format off */
#include "Develop/DieGildeAddOn/game/hst_historical_entry.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

extern int hst_HistoricalEntryCount;
extern int hst_HistoricalRulerEntryCount;
extern HST_HISTORICAL_ENTRY* hst_HistoricalOfficeEntries;
extern HST_HISTORICAL_ENTRY* hst_HistoricalRulerEntries;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004acde0 */
/* ADDRESS: GOLDTL 0x004acf00 */
/* ADDRESS: GOLDDETL 0x0049b240 */
int gm_FreeHistoricalTable(void)
{
	if (hst_HistoricalRulerEntries != 0) {
		m_FreeTracked(hst_HistoricalRulerEntries);
		hst_HistoricalRulerEntries = 0;
	}
	if (hst_HistoricalOfficeEntries != 0) {
		m_FreeTracked(hst_HistoricalOfficeEntries);
		hst_HistoricalOfficeEntries = 0;
	}
	hst_HistoricalEntryCount = 0;
	hst_HistoricalRulerEntryCount = 0;
	gm_CurrentHistoricalOfficeId = -1;
	gm_CurrentHistoricalRulerId = -1;
	gm_NextHistoricalOfficeId = -1;
	gm_NextHistoricalRulerId = -1;
	amt_SelectedSpecialOfficeIdx = -1;
	return 0;
}
