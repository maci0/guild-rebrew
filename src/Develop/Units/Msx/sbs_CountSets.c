#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"

/* ADDRESS: GOLDTL 0x004246e0 */
int sbs_CountSets(void)
{
	char* p;
	int n;

	n = 0;
	p = (char*) sbs_BankManager;
	p = ((SBS_SET_RECORD*) p)->next_set.p;
	while (p != 0) {
		p = ((SBS_SET_RECORD*) p)->next_set.p;
		n++;
	}
	return n;
}
