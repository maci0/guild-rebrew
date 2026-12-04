extern void __cdecl fcn_0050d380(char *, char *, int);
extern unsigned char* g_entity_ptr;
/* ADDRESS: GOLD 0x0051d520 */
unsigned char __cdecl d3_ApplyMatchingSceneBindings(char *p)
{
    int offset;
    char *entry;
    for (offset = 0; offset < 0xa900; offset += 0xa9) {
        entry = *(char **) &g_entity_ptr + offset;
        if (*entry && *(int *)(p + 0x200) == *(int *)(entry + 1))
            fcn_0050d380(p, entry, 2);
    }
    return 1;
}
