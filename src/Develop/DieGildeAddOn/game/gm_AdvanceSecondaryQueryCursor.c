extern int hst_HistoricalRulerEntryCount;
extern int *hst_HistoricalRulerEntries;
extern int gm_CurrentHistoricalRulerId;
extern int gm_NextHistoricalRulerId;

/* ADDRESS: GOLD 0x004ade60 */
void gm_AdvanceSecondaryQueryCursor(void)
{
    int i;
    int count;
    int *base;
    int *p;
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
                if (i < count - 1)
                    gm_NextHistoricalRulerId = base[(i + 1) * 11];
                else
                    gm_NextHistoricalRulerId = -1;
                return;
            }
            i++;
            p += 11;
        } while (i < count);
    }
}
