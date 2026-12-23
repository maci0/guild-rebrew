/* Returns the entry at the pool position modulo a and advances the position. */
extern int gm_ShuffledIndices[128];
extern int cut_ShufflePoolLimit;
extern int cut_ShufflePoolPos;

/* ADDRESS: GOLDTL 0x004dff20 */
/* ADDRESS: GOLDDETL 0x004cc940 */
/* ADDRESS: GOLDDE 0x004de610 */
int gm_NextCyclicShuffledIndex(int a)
{
	int out;

	out = gm_ShuffledIndices[cut_ShufflePoolPos % cut_ShufflePoolLimit] % a;
	cut_ShufflePoolPos++;
	return out;
}
