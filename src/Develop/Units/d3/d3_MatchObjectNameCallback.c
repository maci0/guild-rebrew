extern char d3_FoundSceneObject[];


int __cdecl strcmpi(int, int);

/* ADDRESS: GOLDDE 0x004115f0 */
/* ADDRESS: GOLD 0x004118d0 */
char __cdecl d3_MatchObjectNameCallback(int a1, int a2)
{
	if (strcmpi(a1, a2) == 0) {
		*(int*) &d3_FoundSceneObject = a1;
		return 0;
	}
	return 1;
}
