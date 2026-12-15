#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x00423ac0 */
char* sbs_FindSet(char* set_name)
{
	char* bank_manager;
	char* sample_set;

	sample_set = 0;
	bank_manager = (char*) sbs_BankManager;
	if (bank_manager != 0) {
		for (sample_set = ((SBS_SET_RECORD*) bank_manager)->next_set.p; sample_set != 0;
			 sample_set = ((SBS_SET_RECORD*) sample_set)->next_set.p) {
			if (strcmp(((SBS_SET_RECORD*) sample_set)->set_name, set_name) == 0) {
				break;
			}
		}
	}
	return sample_set;
}
