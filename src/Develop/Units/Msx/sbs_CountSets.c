#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"

/* ADDRESS: GOLDTL 0x004246e0 */
int sbs_CountSets(void)
{
	char* set;
	int set_count;

	set_count = 0;
	set = (char*) sbs_BankManager;
	set = ((SBS_SET_RECORD*) set)->next_set.p;
	while (set != 0) {
		set = ((SBS_SET_RECORD*) set)->next_set.p;
		set_count++;
	}
	return set_count;
}
