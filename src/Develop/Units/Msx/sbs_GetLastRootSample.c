#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

/* ADDRESS: GOLDTL 0x004239e0 */
int* sbs_GetLastRootSample(void)
{
	int* bank_manager;
	int* last_sample;

	last_sample = 0;
	bank_manager = (int*) sbs_BankManager;
	if (bank_manager != 0) {
		last_sample = (int*) ((SBS_SET_RECORD*) bank_manager)->first_sample.p;
		if (last_sample != 0) {
			while (((SBS_SAMPLE_ENTRY*) last_sample)->next_sample != 0) {
				last_sample = (int*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample;
			}
		}
	}
	return last_sample;
}
