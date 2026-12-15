#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x00423a50 */
char* sbs_FindRootSample(char* sample_name)
{
	char* bank_manager;
	char* sample_entry;

	sample_entry = 0;
	bank_manager = (char*) sbs_BankManager;
	if (bank_manager != 0) {
		for (sample_entry = ((SBS_SET_RECORD*) bank_manager)->first_sample.p; sample_entry != 0;
			 sample_entry = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample) {
			if (strcmp(((SBS_SAMPLE_ENTRY*) sample_entry)->sample_name, sample_name) == 0) {
				break;
			}
		}
	}
	return sample_entry;
}
