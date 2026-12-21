/* clang-format off */
#include "Develop/DieGildeAddOn/game/hst_historical_entry.h"
/* clang-format on */

extern HST_HISTORICAL_ENTRY* hst_HistoricalOfficeEntries;
extern HST_HISTORICAL_ENTRY* hst_HistoricalRulerEntries;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int ai_LoadHistoricalDfn(void* tArg);

/* ADDRESS: GOLDTL 0x004acbb0 */
/* ADDRESS: GOLDDETL 0x0049aef0 */
/* ADDRESS: GOLDDE 0x004aca90 */
int gm_LoadHistoricalTable(void)
{
	int r;

	gm_CurrentHistoricalOfficeId = -1;
	gm_CurrentHistoricalRulerId = -1;
	gm_NextHistoricalOfficeId = -1;
	gm_NextHistoricalRulerId = -1;
	amt_SelectedSpecialOfficeIdx = -1;
	r = ai_LoadHistoricalDfn(&hst_HistoricalEntryCount);
	if (r == 0) {
		gm_NextHistoricalOfficeId = hst_HistoricalOfficeEntries->key;
		gm_NextHistoricalRulerId = hst_HistoricalRulerEntries->key;
	}
	return r;
}

/* ADDRESS: GOLD 0x004acdc0 */
/* ADDRESS: GOLDTL 0x004acee0 */
/* ADDRESS: GOLDDETL 0x0049b220 */
/* ADDRESS: GOLDDE 0x004acdc0 */
void gm_ResetHistoricalCursors(void)
{
	gm_NextHistoricalOfficeId = hst_HistoricalOfficeEntries->key;
	gm_NextHistoricalRulerId = hst_HistoricalRulerEntries->key;
}

/* ADDRESS: GOLD 0x004ad010 */
/* ADDRESS: GOLDTL 0x004ad130 */
/* ADDRESS: GOLDDETL 0x0049b470 */
/* ADDRESS: GOLDDE 0x004ad010 */
char* gm_LookupHistoricalEntry(int id, int* kind)
{
	int i;

	for (i = 0; i < hst_HistoricalEntryCount; i++) {
		if (*(int*) ((char*) hst_HistoricalOfficeEntries + i * 0x2c) == id) {
			if (kind != 0) {
				*kind = 0x27;
			}
			return (char*) hst_HistoricalOfficeEntries + i * 0x2c;
		}
	}
	for (i = 0; i < hst_HistoricalRulerEntryCount; i++) {
		if (*(int*) ((char*) hst_HistoricalRulerEntries + i * 0x2c) == id) {
			if (kind != 0) {
				*kind = 0x26;
			}
			return (char*) hst_HistoricalRulerEntries + i * 0x2c;
		}
	}
	return 0;
}
