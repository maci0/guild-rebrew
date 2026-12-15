#include "Develop/DieGildeAddOn/game/game_data.h"

int strncpy(int, int, int);

/* ADDRESS: GOLDTL 0x00424760 */
int* sbs_GetFirstRootSample(int dst, int size)
{
	int* p;
	int* n;
	int* result;

	result = 0;
	p = (int*) sbs_BankManager;
	if (p != 0) {
		n = (int*) p[0x38 / 4];
		if (n != 0) {
			strncpy(dst, (int) n, size);
			result = n;
		}
	}
	return result;
}
