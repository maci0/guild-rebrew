/* ADDRESS: GOLD 0x0044f5f0 */
void __cdecl d3_AccumulateMeshCounts(int unused, int *a)
{
	(void)unused;
	a[7] += a[5];
	a[5] = 0;
	a[11] += a[9];
	a[9] = 0;
}
