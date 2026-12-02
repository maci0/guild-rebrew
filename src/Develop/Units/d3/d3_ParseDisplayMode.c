extern char g_677864[];


int __cdecl sscanf(char*, char*, ...);

/* ADDRESS: GOLDDE 0x004191b0 */
char __cdecl d3_ParseDisplayMode(char* str, int* mode)
{
	char ok;

	ok = 0;
	if (str != 0 && *str != 0 && mode != 0) {
		mode[2] = 0;
		ok = sscanf(str, (char*) &g_677864, mode, mode + 1, mode + 3, mode + 2) == 4;
	}
	return ok;
}
