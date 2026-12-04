int __cdecl fcn_0046bf00(int, int, int, int, int);
void __cdecl fcn_0046c250(int, int);

extern void * g_00f8f080;
/* ADDRESS: GOLD 0x005d7090 */
int __cdecl d2_AddDialogChoiceButton(int a, int b, int c)
{
	int r;
	int off;

	r = fcn_0046bf00(0x20, a * 46 + 10, 0xbf, b, c);
	off = r * 187 * 4;
	*(int *)((char *)*(int *) &g_00f8f080 + off + 0x5c) = 1;
	fcn_0046c250(r, 0x12c);
	return r;
}
