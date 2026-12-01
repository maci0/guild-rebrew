int __cdecl d2_CreateTextButton(int, int, int, int);
int __cdecl d2_AddWindowChild(int, int);

/* ADDRESS: GOLD 0x0046bf00 */
int __cdecl fcn_0046bf00(int a, int b, int c, int d, int i)
{
	int base;
	int r;

	base = i * 964;
	r = d2_CreateTextButton(
		a + *(short *)(base + 0xf8f124),
		b + *(short *)(base + 0xf8f126),
		c,
		d);
	d2_AddWindowChild(r, i);
	return r;
}
