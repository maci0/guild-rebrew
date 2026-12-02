/* ADDRESS: GOLD 0x0043b670 */
char __cdecl d3_InvalidateObjectState(char* a, char b)
{
	a[0x210] = (char) (a[0x210] | 4);
	if (b != 0)
		a[0x212] = (char) (a[0x212] & 0x7f);
	a[0x213] = (char) (a[0x213] & 0xfe);
	return 1;
}
