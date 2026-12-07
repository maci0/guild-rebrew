#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x004239e0 */
int* sbs_GetLastRootSample(void)
{
	int* p;
	int* result;

	result = 0;
	p = (int*) sbs_BankManager;
	if (p != 0) {
		result = (int*) p[0x38 / 4];
		if (result != 0) {
			while (*(int**) ((char*) result + 0x104) != 0) {
				result = *(int**) ((char*) result + 0x104);
			}
		}
	}
	return result;
}
