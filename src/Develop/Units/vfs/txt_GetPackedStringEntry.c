/* Walks a packed string list: index entries (plus 4 more when mode == 8) are
 * skipped, entry 4 or a nonempty entry 6 become the fallback returned for
 * mode == 8. */
/* ADDRESS: GOLD 0x0042c3b0 */
/* ADDRESS: GOLDDE 0x0042c3b0 */
char* txt_GetPackedStringEntry(char* entries, int index, char mode)
{
	char* p;
	int i;
	int len;
	char* alt;
	int limit;

	p = entries;
	i = 0;
	if (mode == 8) {
		index += 4;
		alt = entries;
	}
	limit = index - 1;
	while (i < limit) {
		len = 0;
		while (p[len++] != 0) {
		}
		p = p + len - 1;
		if (p == 0) {
			return entries;
		}
		p++;
		i++;
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (i == 4) {
			alt = p;
		}
		else if (i == 6 && *p != 0) {
			alt = p;
		}
	}
	if (*p == 0) {
		if (mode == 4) {
			p = entries;
		}
		else if (mode == 8) {
			p = alt;
		}
	}
	return p;
}
