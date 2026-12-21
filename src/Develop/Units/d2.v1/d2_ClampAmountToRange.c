#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLDDETL 0x005aae90 */
/* ADDRESS: GOLDDE 0x005bd060 */
int d2_ClampAmountToRange(int lo, int v, int n, int* out)
{
	int hi;

	if (lo < 1 || n < 1) {
		return 0;
	}
	hi = n * 10000 + lo;
	*out = MAX(MIN(v, hi), lo);
	return 1;
}
