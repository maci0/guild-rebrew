/* ADDRESS: GOLDTL 0x0042b2f0 */
/* ADDRESS: GOLDDETL 0x004256a0 */
/* ADDRESS: GOLD 0x0042c3b0 */
/* ADDRESS: GOLDDE 0x0042c3b0 */
char* io_SelectDelimitedString(char* base, int count, char mode)
{
	char* p;
	int n;
	int i;
	char* sel;
	int limit;

	p = base;
	n = 0;
	if (mode == 8) {
		count += 4;
		sel = base;
	}
	limit = count - 1;
	while (n < limit) {
		i = 0;
		while (p[i++] != 0) {
		}
		p = p + i - 1;
		if (p == 0) {
			return base;
		}
		p++;
		n++;
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (n == 4) {
			sel = p;
		}
		else if (n == 6 && *p != 0) {
			sel = p;
		}
	}
	if (*p == 0) {
		if (mode == 4) {
			p = base;
		}
		else if (mode == 8) {
			p = sel;
		}
	}
	return p;
}
