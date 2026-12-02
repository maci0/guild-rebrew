/* ADDRESS: GOLD 0x004adec0 */
void __cdecl gm_AdvancePrimaryQueryCursor(void)
{
    int i;
    int count;
    int *base;
    int *p;
    int selected;
    count = *(int *)0x600f40;
    i = 0;
    if (count > 0) {
        base = *(int **)0x600f48;
        selected = *(int *)0x6f0714;
        p = base;
        do {
            if (*p == selected) {
                *(int *)0x6f0710 = selected;
                if (i < count - 1)
                    *(int *)0x6f0714 = base[(i + 1) * 11];
                else
                    *(int *)0x6f0714 = -1;
                return;
            }
            i++;
            p += 11;
        } while (i < count);
    }
}
