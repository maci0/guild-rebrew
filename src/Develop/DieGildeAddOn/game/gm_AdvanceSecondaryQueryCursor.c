#define hst_HistoricalRulerEntryCount (*(int*) 0x600f44)
#define hst_HistoricalRulerEntries (*(int**) 0x600f4c)
#define gm_CurrentHistoricalRulerId (*(int*) 0x6f0718)
#define gm_NextHistoricalRulerId (*(int*) 0x6f071c)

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
		base = hst_HistoricalRulerEntries;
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
