int evt_LogScriptError(int, int, int);

extern char* evt_CurrentScript;
/* ADDRESS: GOLD 0x0040d1e0 */
/* ADDRESS: GOLDDE 0x0040d1e0 */
int CharacterSitsDown(int* a)
{
	int e;
	int v;

	e = *a;
	if (e == 0) {
		evt_LogScriptError(
			*(int*) &evt_CurrentScript,
			*(int*) (*(int*) &evt_CurrentScript + 0x118),
			((int) "CharacterSitsDown(): invalid character")
		);
		return 0;
	}
	v = *(unsigned char*) (e + 0x8c);
	if (v & 0x10) {
		return 1;
	}
	return 0;
}
