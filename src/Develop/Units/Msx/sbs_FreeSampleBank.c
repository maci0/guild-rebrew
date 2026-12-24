#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x00424040 */
int sbs_FreeSampleBank(char* set_name)
{
	int result;
	char* previous_set;
	char* sample_set;

	result = 0;
	previous_set = 0;
	if (set_name != 0) {
		result = sbs_RemoveSetSamples(set_name, 0);
		if (result == 0) {
			sample_set = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p;
			if (sample_set != 0) {
				do {
					if (strcmp(((SBS_SET_RECORD*) sample_set)->set_name, set_name) == 0) {
						if (previous_set != 0) {
							((SBS_SET_RECORD*) previous_set)->next_set.p = ((SBS_SET_RECORD*) sample_set)->next_set.p;
						}
						else {
							((SBS_SET_RECORD*) sbs_BankManager)->next_set.p =
								((SBS_SET_RECORD*) sample_set)->next_set.p;
						}
						m_FreeTracked(sample_set);
						sbs_BankCount++;
						break;
					}
					previous_set = sample_set;
					sample_set = ((SBS_SET_RECORD*) sample_set)->next_set.p;
				} while (sample_set != 0);
			}
		}
	}
	else {
		sample_set = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p;
		while (sample_set != 0) {
			if (sbs_FreeSampleBank(sample_set) != 0) {
				result = -1;
				break;
			}
			sample_set = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p;
			sbs_BankCount++;
		}
	}
	return result;
}
