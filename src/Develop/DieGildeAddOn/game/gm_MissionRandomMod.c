extern unsigned int gm_RandomSeed;

/* ADDRESS: GOLDTL 0x004b3b80 */
/* ADDRESS: GOLDDETL 0x004a1e70 */
/* ADDRESS: GOLDDE 0x004b3a10 */
unsigned int gm_MissionRandomMod(unsigned int n)
{
	gm_RandomSeed = gm_RandomSeed * 0x41c64e6d + 0x3039;
	return *((unsigned short*) &gm_RandomSeed + 1) % 0x7fffu % n;
}
