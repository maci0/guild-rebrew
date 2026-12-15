#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

char* sbs_FindSet(char*);

/* ADDRESS: GOLDTL 0x00423de0 */
int sbs_RenameCurrentSet(char* newSetName)
{
	int result = 0;

	if (sbs_BankManager != 0) {
		strncpy(sbs_BankManager, newSetName, 0x32);
		sbs_BankCount++;
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x00423f20 */
int sbs_RenameNamedSet(char* setName, char* newSetName)
{
	int result = 0;
	char* p;

	p = sbs_FindSet(setName);
	if (p != 0) {
		strncpy(p, newSetName, 0x32);
		sbs_BankCount++;
	}
	else {
		result = -1;
	}
	return result;
}
