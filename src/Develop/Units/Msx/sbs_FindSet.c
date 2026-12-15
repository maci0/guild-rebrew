#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x00423ac0 */
char* sbs_FindSet(char* s)
{
	char* g;
	char* p;

	p = 0;
	g = (char*) sbs_BankManager;
	if (g != 0) {
		for (p = ((SBS_SET_RECORD*) g)->next_set.p; p != 0; p = ((SBS_SET_RECORD*) p)->next_set.p) {
			if (strcmp(p, s) == 0) {
				break;
			}
		}
	}
	return p;
}
