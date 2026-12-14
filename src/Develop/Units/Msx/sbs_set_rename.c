#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

char* sbs_FindSet(char*);

/* ADDRESS: GOLDTL 0x00423de0 */
int sbs_RenameCurrentSet(char* s)
{
	int r = 0;

	if (sbs_BankManager != 0) {
		strncpy(sbs_BankManager, s, 0x32);
		sbs_BankCount++;
	}
	else {
		r = -1;
	}
	return r;
}

/* ADDRESS: GOLDTL 0x00423f20 */
int sbs_RenameNamedSet(char* a1, char* s)
{
	int r = 0;
	char* p;

	p = sbs_FindSet(a1);
	if (p != 0) {
		strncpy(p, s, 0x32);
		sbs_BankCount++;
	}
	else {
		r = -1;
	}
	return r;
}
