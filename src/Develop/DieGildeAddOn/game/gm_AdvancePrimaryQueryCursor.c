extern int gm_CurrentHistoricalOfficeId;
extern int gm_NextHistoricalOfficeId;
extern int hst_HistoricalEntryCount;
/* ADDRESS: GOLD 0x004adec0 */
/* ADDRESS: GOLDDE 0x004adec0 */
void gm_AdvancePrimaryQueryCursor(void)
{
	int i;
	int count;
	int* base;
	int* p;
	int selected;
	count = hst_HistoricalEntryCount;
	i = 0;
	if (count > 0) {
		base = *(int**) 0x600f48;
		selected = gm_NextHistoricalOfficeId;
		p = base;
		do {
			if (*p == selected) {
				gm_CurrentHistoricalOfficeId = selected;
				if (i < count - 1) {
					gm_NextHistoricalOfficeId = base[(i + 1) * 11];
				}
				else {
					gm_NextHistoricalOfficeId = -1;
				}
				return;
			}
			i++;
			p += 11;
		} while (i < count);
	}
}
