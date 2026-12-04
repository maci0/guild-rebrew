
// gm_SumContainerGold — sum [n+0xe] over iteration.

int gm_QueryEntities(int, int, int, int);
int fcn_004ffcc0(void);

int gm_SumContainerGold(int containerId)
{
	int total;
	char* entry;
	total = 0;
	entry = (char*) gm_QueryEntities(containerId, 1, 4, 9);
	if (entry != 0) {
		do {
			total += *(int*) (entry + 0xe);
			entry = (char*) fcn_004ffcc0();
		} while (entry != 0);
	}
	return total;
}
