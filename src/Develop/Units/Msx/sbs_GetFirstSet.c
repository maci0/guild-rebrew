#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"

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
		firstSet = (int*) ((SBS_SET_RECORD*) bankManager)->next_set.p;
		if (firstSet != 0) {
			strncpy(outputNameBuffer, (int) firstSet, bufferSize);
			result = firstSet;
		}
	}
	return result;
}
