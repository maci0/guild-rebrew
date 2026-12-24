extern int gm_ShuffledIndices[128];
extern char cut_ShufflePoolLimit[];
extern char cut_ShufflePoolPos[];

void gm_GenerateShuffledIndices(int, int);

/* Fills the shuffle table with count shuffled indices and restarts the cycle. */
/* ADDRESS: GOLDTL 0x004dfef0 */
/* ADDRESS: GOLDDETL 0x004cc910 */
/* ADDRESS: GOLD 0x004de5e0 */
/* ADDRESS: GOLDDE 0x004de5e0 */
void cut_InitShufflePool(int count)
{
	gm_GenerateShuffledIndices(count, (int) gm_ShuffledIndices);
	*(int*) cut_ShufflePoolLimit = count;
	*(int*) cut_ShufflePoolPos = 0;
}
