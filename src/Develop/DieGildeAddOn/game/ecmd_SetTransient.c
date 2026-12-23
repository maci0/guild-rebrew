void evt_LogScriptError(int, int, int);

extern char* evt_CurrentScript;
/* ADDRESS: GOLD 0x0040ef40 */
/* ADDRESS: GOLDDE 0x0040ef40 */
int ecmd_SetTransient(int* slot, unsigned char* tag)
{
	int obj;
	int g;
	unsigned char cur;
	unsigned char t;

	obj = *slot;
	if (obj == 0) {
		g = *(int*) &evt_CurrentScript;
		evt_LogScriptError(g, *(int*) (g + 0x118), ((int) "SetTransient: Illegal object..."));
		return 0;
	}
	cur = *(unsigned char*) (obj + 0x212);
	t = *tag;
	*(unsigned char*) (obj + 0x212) = ((cur & ~0x0c) | ((t << 2) & 0x0c));
	return 1;
}
