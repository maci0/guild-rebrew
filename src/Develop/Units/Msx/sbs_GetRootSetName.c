#include "Develop/DieGildeAddOn/game/game_data.h"

int strncpy(int, int, int);

/* ADDRESS: GOLDTL 0x00424870 */
int sbs_GetRootSetName(int nameBuf, int bufSize)
{
	int r = 0;

	if ((int) sbs_BankManager != 0) {
		strncpy(nameBuf, (int) sbs_BankManager, bufSize);
	}
	else {
		r = -1;
	}
	return r;
}
