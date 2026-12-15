#include "Develop/DieGildeAddOn/game/game_data.h"

int strncpy(int, int, int);

/* ADDRESS: GOLDTL 0x00424810 */
int* sbs_GetFirstSet(int nameBuf, int bufSize)
{
	int* p;
	int* n;
	int* result;

	result = 0;
	p = (int*) sbs_BankManager;
	if (p != 0) {
		n = (int*) p[0x3c / 4];
		if (n != 0) {
			strncpy(nameBuf, (int) n, bufSize);
			result = n;
		}
	}
	return result;
}
