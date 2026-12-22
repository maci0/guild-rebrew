/* ADDRESS: GOLD 0x0043b670 */
/* ADDRESS: GOLDDE 0x0043b670 */
char d3_InvalidateNodeRenderCacheCallback(char* a, char b)
{
	a[0x210] = (a[0x210] | 4);
	if (b != 0) {
		a[0x212] = (a[0x212] & 0x7f);
	}
	a[0x213] = (a[0x213] & 0xfe);
	return 1;
}
