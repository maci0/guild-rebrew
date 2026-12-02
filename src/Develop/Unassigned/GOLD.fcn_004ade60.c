/* ADDRESS: GOLD 0x004ade60 */
void __cdecl gm_AdvanceSecondaryQueryCursor(void)
{
    int i;
    int count;
    int *base;
    int *p;
    int selected;
    count = *(int *)0x600f44;
    i = 0;
    if (count > 0) {
        base = *(int **)0x600f4c;
        selected = *(int *)0x6f071c;
        p = base;
        do {
            if (*p == selected) {
                *(int *)0x6f0718 = selected;
                if (i < count - 1)
                    *(int *)0x6f071c = base[(i + 1) * 11];
                else
                    *(int *)0x6f071c = -1;
                return;
            }
            i++;
            p += 11;
        } while (i < count);
    }
}
