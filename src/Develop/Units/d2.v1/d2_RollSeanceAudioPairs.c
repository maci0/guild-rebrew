unsigned short gm_RandomMod(int);

/* ADDRESS: GOLDDETL 0x00574160 */
/* ADDRESS: GOLDDE 0x00585c40 */
void d2_RollSeanceAudioPairs(int n, int* a, int* b, int base)
{
	int i;
	int v;

	for (i = 0; i < n; i += 2) {
		v = gm_RandomMod(3);
		b[i] = v;
		b[i + 1] = v;
		a[i] = v + base;
		a[i + 1] = b[i] + base + 3;
		base += 6;
	}
}
