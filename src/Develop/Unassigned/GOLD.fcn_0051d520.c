extern void __cdecl fcn_0050d380(char *, char *, int);
/* ADDRESS: GOLD 0x0051d520 */
unsigned char __cdecl d3_ApplyMatchingSceneBindings(char *p)
{
    int offset;
    char *entry;
    for (offset = 0; offset < 0xa900; offset += 0xa9) {
        entry = *(char **)0x889f74 + offset;
        if (*entry && *(int *)(p + 0x200) == *(int *)(entry + 1))
            fcn_0050d380(p, entry, 2);
    }
    return 1;
}
