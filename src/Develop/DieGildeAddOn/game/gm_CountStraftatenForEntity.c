/* Count slots [p]==1 with [p-0xf]==a. */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004f39b0 */
/* ADDRESS: GOLDDE 0x004f39b0 */
int gm_CountStraftatenForEntity(int a)
{
	int p;
	int n;

	n = 0;
	for (p = 0x91f725; p < 0x925125; p += 0x2d) {
		if (*(int*) (p - 0xf) == a && *(int*) p == 1) {
			n++;
		}
	}
	return n;
}
#else
/* ADDRESS: GOLDTL 0x004f5da0 */
/* ADDRESS: GOLDDETL 0x004e1b80 */
int gm_CountStraftatenForEntity(int a)
{
	int p;
	int n;
	n = 0;
#if defined(REBREW_GOLDDETL)
	for (p = 0x94b8e5; p < 0x9512e5; p += 0x2d) {
#else
	for (p = 0x9a3825; p < 0x9a9225; p += 0x2d) {
#endif
		if (*(int*) (p - 0xf) == a && *(int*) p == 1) {
			n++;
		}
	}
	return n;
}
#endif
