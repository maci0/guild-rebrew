void __cdecl evt_LogScriptError(int, int, int);

extern char * evt_CurrentScript;
/* ADDRESS: GOLD 0x0040eef0 */
int __cdecl fcn_0040eef0(int *slot, unsigned char *tag)
{
	int obj;
	int g;
	unsigned char cur;
	unsigned char t;

	obj = *slot;
	if (obj == 0) {
		g = *(int *) &evt_CurrentScript;
		evt_LogScriptError(g, *(int *)(g + 0x118), 0x5f2968);
		return 0;
	}
	cur = *(unsigned char *)(obj + 0x212);
	t = *tag;
	*(unsigned char *)(obj + 0x212) = (unsigned char)((cur & ~0x10) | ((t << 4) & 0x10));
	return 1;
}
