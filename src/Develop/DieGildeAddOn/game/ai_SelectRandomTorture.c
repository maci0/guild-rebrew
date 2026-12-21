/* Calls gm_RandomMod(7), masks to 16 bits. */
int gm_RandomMod(int n);

/* ADDRESS: GOLDDETL 0x00482640 */
/* ADDRESS: GOLDDE 0x004941d0 */
int ai_SelectRandomTorture(void)
{
	return gm_RandomMod(7) & 0xffff;
}
