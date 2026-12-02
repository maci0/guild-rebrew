extern char evt_ScriptSlots[];
extern char* evt_CurrentScript;

void __cdecl evt_RequestScriptExit(char*);
extern char str_CallUserFunction_Invalid_userfunction[];

void __cdecl evt_LogScriptError(void*, int, void*);
extern char str_CallUserFunctionExtended_Invalid_userfunction[];

void __cdecl evt_LogScriptError(void*, int, void*);

/* Iterate the 128 0xc98-byte records behind g_6b7e94 and call evt_RequestScriptExit
 * for each active record whose owner differs from g_6b7e98's record. */
/* ADDRESS: GOLDTL 0x0040c6d0 */
/* ADDRESS: GOLDDE 0x0040b4e0 */
int __cdecl KillLocalScripts(void)
{
    int i;
    int id;
    char* obj;

    for (i = 0; i < 128; i++) {
        obj = *(char**) &evt_ScriptSlots + i * 0xc98;
        id = *(int*) (obj + 0x100);
        if (id == -1)
            continue;
        if ((*(unsigned char*) (obj + 0x124) & 1) == 0)
            continue;
        if (*(int*) (obj + 0x104) != *(int*) (evt_CurrentScript + 0x104))
            continue;
        if (id == *(int*) (evt_CurrentScript + 0x100))
            continue;
        evt_RequestScriptExit(obj);
    }
    return 0;
}

/* ADDRESS: GOLD 0x0040b820 */
/* ADDRESS: GOLDTL 0x0040c740 */
/* ADDRESS: GOLDDE 0x0040b550 */
int __cdecl CallUserFunction(int** pp, int** pp2)
{
	void* g;

	if (*pp == 0) {
		g = evt_CurrentScript;
		evt_LogScriptError(g, *(int*) ((char*) g + 0x118), str_CallUserFunction_Invalid_userfunction);
		return 0;
	}
	((int (__cdecl*) (int*)) * pp)(*pp2);
	return 1;
}

/* ADDRESS: GOLD 0x0040b860 */
/* ADDRESS: GOLDTL 0x0040c780 */
/* ADDRESS: GOLDDE 0x0040b590 */
int __cdecl CallUserFunctionExtended(int** pp, int** pp2, int** pp3)
{
	void* g;

	if (*pp == 0) {
		g = evt_CurrentScript;
		evt_LogScriptError(g, *(int*) ((char*) g + 0x118), str_CallUserFunctionExtended_Invalid_userfunction);
		return 0;
	}
	((int (__cdecl*) (int*, int*)) * pp)(*pp2, *pp3);
	return 1;
}
