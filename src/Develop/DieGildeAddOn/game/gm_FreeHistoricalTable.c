#include "Develop/DieGildeAddOn/game/g_67fbb0.h"
#include "Develop/Units/m_alloc/m_alloc.h"

extern int hst_HistoricalEntryCount;
extern int hst_HistoricalRulerEntryCount;
extern Entry2c* hst_HistoricalOfficeEntries;
extern Entry2c* hst_HistoricalRulerEntries;
#include "Develop/DieGildeAddOn/game/game_data.h"


/* ADDRESS: GOLD 0x004acde0 */
/* ADDRESS: GOLDTL 0x004acf00 */
/* ADDRESS: GOLDDE 0x0049b240 */
int __cdecl gm_FreeHistoricalTable(void)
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
