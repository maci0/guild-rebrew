int strncmp(const char*, const char*, unsigned int);

extern int d3_CollectedNodeCount;
extern char* d3_CollectedNodes[];

/* ADDRESS: GOLD 0x004d2550 */
/* ADDRESS: GOLDDE 0x004d2550 */
char d3_CollectMismatchedWareObjects(char* s, int b)
{
	unsigned short w;
	int slot;
	char* rec;
	int inner;

	inner = *(int*) (b + 0x16c);
	if (strncmp(s, "WARE_", 5) == 0) {
		rec = *(char**) (s + 0x200);
		w = *(unsigned short*) inner;
		if (*(int*) (rec + 0xa) != w) {
			slot = d3_CollectedNodeCount;
			d3_CollectedNodes[slot] = s;
			d3_CollectedNodeCount = slot + 1;
		}
	}
	return 1;
}
