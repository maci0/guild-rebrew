extern char g_9afe00[];
extern char cut_ShufflePoolLimit[];
extern char cut_ShufflePoolPos[];
/* cut_InitShufflePool -- register the name and clear the pending flag. */

void gm_GenerateShuffledIndices(int, int);

/* ADDRESS: GOLDTL 0x004dfef0 */
/* ADDRESS: GOLDDETL 0x004cc910 */
void cut_InitShufflePool(int count)
{
	gm_GenerateShuffledIndices(count, (int) &g_9afe00);
	*(int*) &cut_ShufflePoolLimit = count;
	*(int*) &cut_ShufflePoolPos = 0;
}
