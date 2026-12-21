unsigned short gm_RandomMod(unsigned short n);

/* ADDRESS: GOLDDETL 0x004f3f00 */
/* ADDRESS: GOLDDE 0x00505d30 */
void gm_RandomizeIntArray(unsigned int n, int* arr)
{
	unsigned int c;
	int cnt;
	int j;
	unsigned int a;
	unsigned int b;
	int t;

	if (n < 2) {
		return;
	}
	c = n >> 2;
	if (c <= 1) {
		c = 1;
	}
	cnt = (n >> 1) + c;
	j = 0;
	while (j < cnt) {
		a = gm_RandomMod(n);
		b = gm_RandomMod(n);
		if (a != b) {
			t = arr[a];
			arr[a] = arr[b];
			arr[b] = t;
			j++;
		}
	}
}
