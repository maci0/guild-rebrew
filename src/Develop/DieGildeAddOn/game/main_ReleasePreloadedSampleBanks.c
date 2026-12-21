extern int main_PreloadedSampleBanks[0x80];
/* Drop every entry of a second pointer table. */

int sb_ReleaseSampleBank(char* bank_to_release);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00538010 */
/* ADDRESS: GOLDDE 0x00537db0 */
void main_ReleasePreloadedSampleBanks(void)
{
	int p;
	for (p = 0x75df20; p < 0x75e120; p += 4) {
		if (*(int*) p != 0) {
			sb_ReleaseSampleBank(*(char**) p);
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x0053f8f0 */
/* ADDRESS: GOLDDETL 0x00526400 */
void main_ReleasePreloadedSampleBanks(void)
{
	int* entry;

	for (entry = (int*) &main_PreloadedSampleBanks; (int) entry < ((int) &main_PreloadedSampleBanks + 0x200); entry++) {
		if (*entry != 0) {
			sb_ReleaseSampleBank((char*) *entry);
		}
	}
}
#endif
