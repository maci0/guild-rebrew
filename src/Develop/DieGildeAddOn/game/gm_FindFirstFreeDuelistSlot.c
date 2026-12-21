/* gm_FindFirstFreeDuelistSlot: first index holding -1 in the 16-int array, else -1. */

/* ADDRESS: GOLD 0x004d0cd0 */
/* ADDRESS: GOLDTL 0x004d1d20 */
/* ADDRESS: GOLDDETL 0x004bf010 */
/* ADDRESS: GOLDDE 0x004d0cd0 */
int gm_FindFirstFreeDuelistSlot(int* slots)
{
	int i;
	for (i = 0; i < 0x10; i++) {
		if (slots[i] == -1) {
			return i;
		}
	}
	return -1;
}
