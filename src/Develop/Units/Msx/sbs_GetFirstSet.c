#include "Develop/DieGildeAddOn/game/game_data.h"

int strncpy(int, int, int);

/* ADDRESS: GOLDTL 0x00424810 */
int* sbs_GetFirstSet(int outputNameBuffer, int bufferSize)
{
	int* bankManager;
	int* firstSet;
	int* result;

	result = 0;
	bankManager = (int*) sbs_BankManager;
	if (bankManager != 0) {
		firstSet = (int*) bankManager[0x3c / 4];
		if (firstSet != 0) {
			strncpy(outputNameBuffer, (int) firstSet, bufferSize);
			result = firstSet;
		}
	}
	return result;
}
