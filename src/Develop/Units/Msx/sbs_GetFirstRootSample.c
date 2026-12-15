#include "Develop/DieGildeAddOn/game/game_data.h"

int strncpy(int, int, int);

/* ADDRESS: GOLDTL 0x00424760 */
int* sbs_GetFirstRootSample(int outputNameBuffer, int bufferSize)
{
	int* bankManager;
	int* firstSample;
	int* result;

	result = 0;
	bankManager = (int*) sbs_BankManager;
	if (bankManager != 0) {
		firstSample = (int*) bankManager[0x38 / 4];
		if (firstSample != 0) {
			strncpy(outputNameBuffer, (int) firstSample, bufferSize);
			result = firstSample;
		}
	}
	return result;
}
