#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"

/* ADDRESS: GOLDTL 0x004239b0 */
void* sbs_GetLastSet(void)
{
	char* bank_manager;
	void* last_set;

	last_set = 0;
	bank_manager = (char*) sbs_BankManager;
	if (bank_manager != 0) {
		last_set = ((SBS_SET_RECORD*) bank_manager)->next_set.vp;
		if (last_set != 0) {
			while (((SBS_SET_RECORD*) last_set)->next_set.vp != 0) {
				last_set = ((SBS_SET_RECORD*) last_set)->next_set.vp;
			}
		}
	}
	return last_set;
}
