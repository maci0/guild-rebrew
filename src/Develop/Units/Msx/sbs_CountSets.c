#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x004246e0 */
int sbs_CountSets(void)
{
	char* p;
	int n;

	n = 0;
	p = (char*) sbs_BankManager;
	p = *(char**) (p + 0x3c);
	while (p != 0) {
		p = *(char**) (p + 0x3c);
		n++;
	}
	return n;
}
