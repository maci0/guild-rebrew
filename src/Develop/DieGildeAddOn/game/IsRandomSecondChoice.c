int gm_RandomMod(int);

/* Inferred name; the native caller passes an unused event pointer. */
/* ADDRESS: GOLDDETL 0x00482620 */
/* ADDRESS: GOLDDE 0x004941b0 */
int IsRandomSecondChoice(int* unused_event)
{
	return (short) gm_RandomMod(2) != 0;
}
