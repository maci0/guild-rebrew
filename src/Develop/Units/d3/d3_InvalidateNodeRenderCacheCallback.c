#ifdef REBREW_GOLD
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
#else
/* ADDRESS: GOLDTL 0x00438a80 */
/* ADDRESS: GOLDDETL 0x00431c60 */
char d3_InvalidateNodeRenderCacheCallback(char* p, char clearBit)
{
	*(unsigned char*) (p + 0x214) |= 4;
	if (clearBit != 0) {
		*(unsigned char*) (p + 0x216) &= 0xdf;
	}
	*(unsigned char*) (p + 0x216) &= 0xbf;
	return 1;
}
#endif
