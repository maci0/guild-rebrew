#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x004246c0 */
int sbs_CountRootSamples(void)
{
	char* p;
	int n;

	n = 0;
	p = (char*) sbs_BankManager;
	p = *(char**) (p + 0x38);
	while (p != 0) {
		p = *(char**) (p + 0x104);
		n++;
	}
	return n;
}
