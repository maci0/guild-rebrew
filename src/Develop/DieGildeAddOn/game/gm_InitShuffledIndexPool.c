/* cut_InitShufflePool -- fills the shuffle table with count shuffled indices and restarts the cycle.
 * GOLD keeps its literal limit address: naming it lowers gm_NextCyclicShuffledIndex from EXACT to RELOC. */

#if defined(REBREW_GOLDDE)
extern char cut_ShufflePoolLimit[];
#define SHUFFLE_LIMIT_ADDR ((int) cut_ShufflePoolLimit)
#else
#define SHUFFLE_LIMIT_ADDR 0x60d350
#endif
int gm_GenerateShuffledIndices(int, int);

/* ADDRESS: GOLDDE 0x004de5e0 */
void cut_InitShufflePool(int count)
{
	gm_GenerateShuffledIndices(count, 0x92bcc0);
	*(int*) SHUFFLE_LIMIT_ADDR = count;
	*(int*) 0x6f0db0 = 0;
}
