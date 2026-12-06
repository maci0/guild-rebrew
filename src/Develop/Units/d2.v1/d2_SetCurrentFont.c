int __cdecl d2_GetResourceData(int index);

extern char *g_6ed918;
extern int g_6ed948;
extern int g_5fe718;
extern int g_5fe73c;
extern int g_5fe724;
extern int g_5fe728;
extern int g_f8f084;
/* ADDRESS: GOLD 0x00476020 */
int __cdecl d2_SetCurrentFont(int index)
{
    int rec;
    int slot;

    if (*(int *)(g_6ed918 + index * 0x54 + 0x3c) != 7) {
        return 0;
    }

    rec = d2_GetResourceData(index);
    slot = g_5fe73c;
    g_6ed948 = rec;
    g_5fe718 = index;
    g_f8f084 = (unsigned short)*(unsigned short *)((char *)rec + 0x2e);

    if (index != slot) {
        slot += 2;
        g_5fe724 = 4;
    }
    if (index == slot) {
        g_5fe724 = 8;
    }
    g_5fe728 = 2;

    return rec;
}
