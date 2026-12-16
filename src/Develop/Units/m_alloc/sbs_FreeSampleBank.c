#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x00424040 */
int sbs_FreeSampleBank(char* set_name)
{
	char* sample_set;
	int release_all_result;
	char* previous_set;
	volatile int saved_remove_result;
	int remove_result;

	release_all_result = 0;
	previous_set = 0;

	if (set_name != 0) {
		remove_result = sbs_RemoveSetSamples(set_name, 0);
		saved_remove_result = remove_result;
		if (remove_result != 0) {
			return remove_result;
		}
		for (sample_set = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p; sample_set != 0;
			 sample_set = ((SBS_SET_RECORD*) sample_set)->next_set.p) {
			if (strcmp(((SBS_SET_RECORD*) sample_set)->set_name, set_name) == 0) {
				if (previous_set != 0) {
					((SBS_SET_RECORD*) previous_set)->next_set.p = ((SBS_SET_RECORD*) sample_set)->next_set.p;
				}
				else {
					((SBS_SET_RECORD*) sbs_BankManager)->next_set.p = ((SBS_SET_RECORD*) sample_set)->next_set.p;
				}
				m_FreeTracked(sample_set);
				sbs_BankCount++;
				return saved_remove_result;
			}
			previous_set = sample_set;
		}
		return saved_remove_result;
	}
	for (sample_set = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p; sample_set != 0;
		 sample_set = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p, sbs_BankCount++) {
		if (sbs_FreeSampleBank(sample_set) != 0) {
			return -1;
		}
	}
	return release_all_result;
}
