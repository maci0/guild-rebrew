/* gm_InitShuffledIndexPool -- gm_GenerateShuffledIndices(a, 0x92bcc0); [0x60d350]=a; [0x6f0db0]=0. */

int gm_GenerateShuffledIndices(int, int);

/* ADDRESS: GOLDDE 0x004de5e0 */
void gm_InitShuffledIndexPool(int count)
{
	gm_GenerateShuffledIndices(count, 0x92bcc0);
	*(int*) 0x60d350 = count;
	*(int*) 0x6f0db0 = 0;
}
