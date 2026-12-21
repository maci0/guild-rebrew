/* ADDRESS: GOLDTL 0x004b47e0 */
/* ADDRESS: GOLDDETL 0x004a2ad0 */
/* ADDRESS: GOLDDE 0x004b4670 */
int gm_HasSkillThreshold(unsigned char* stats, char* thr)
{
	int i;
	int n;

	for (i = 0, n = 0; i < 5; i++) {
		if (stats[i + 0x80] * 0.023809524f >= *(int*) (thr + 0x18)) {
			n++;
		}
	}
	return n >= *(int*) (thr + 0x14);
}
