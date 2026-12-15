#include "Develop/DieGildeAddOn/game/game_data.h"

int strncpy(int, int, int);

/* ADDRESS: GOLDTL 0x00424870 */
int sbs_GetRootSetName(int name_buffer, int buffer_size)
{
	int result = 0;

	if ((int) sbs_BankManager != 0) {
		strncpy(name_buffer, (int) sbs_BankManager, buffer_size);
	}
	else {
		result = -1;
	}
	return result;
}
