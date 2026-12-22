/* gm_SumQueryEntryValues -- sum [n+0xe] over iteration. */

int gm_QueryEntities(int, int, int, int);
void* gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLDDE 0x00509e30 */
int gm_SumQueryEntryValues(int containerId)
{
	int total;
	char* entry;
	total = 0;
	entry = (char*) gm_QueryEntities(containerId, 1, 4, 9);
	if (entry != 0) {
		do {
			total += *(int*) (entry + 0xe);
			entry = gm_NextEntityQueryMatch();
		} while (entry != 0);
	}
	return total;
}
