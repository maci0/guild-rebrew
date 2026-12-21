/* d2_CountActiveListRows -- count non-(-1) of 16 entries (stride 0x1c). */

/* ADDRESS: GOLDTL 0x005a59b0 */
/* ADDRESS: GOLDDETL 0x0058a6c0 */
/* ADDRESS: GOLDDE 0x0059c6e0 */
int d2_CountActiveListRows(char* a)
{
	int i;
	int c;
	c = 0;
	for (i = 0; i < 0x10; i++) {
		if (*(int*) (a + i * 0x1c) != -1) {
			c++;
		}
	}
	return c;
}
