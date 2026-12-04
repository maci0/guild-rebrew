char* __cdecl evt_LoadGfxScript(int id);
extern int __cdecl fcn_00429ab0(char *, int, int);
extern char * evt_CurrentScript;
/* ADDRESS: GOLD 0x0040b680 */
char *__cdecl fcn_0040b680(int *name, int *value)
{
    char *p;
    p = evt_LoadGfxScript(*name);
    if (!p)
        return 0;
    *(int *)(p + 0x104) = *(int *)(evt_CurrentScript + 0x104);
    *(int *)(p + 0xc8c) = *(int *)(evt_CurrentScript + 0xc8c);
    *(int *)(p + 0xc90) = *(int *)(evt_CurrentScript + 0xc90);
    fcn_00429ab0(p, 1, *value);
    return p;
}
