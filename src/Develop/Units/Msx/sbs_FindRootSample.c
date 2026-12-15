#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x00423a50 */
char* sbs_FindRootSample(char* s)
{
	char* g;
	char* p;

	p = 0;
	g = (char*) sbs_BankManager;
	if (g != 0) {
		for (p = *(char**) (g + 0x38); p != 0; p = *(char**) (p + 0x104)) {
			if (strcmp(p, s) == 0) {
				break;
			}
		}
	}
	return p;
}
