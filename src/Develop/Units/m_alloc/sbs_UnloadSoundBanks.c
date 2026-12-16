#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x004245b0 */
int sbs_UnloadSoundBanks(char* sample_name)
{
	char* sample_entry;
	char* previous_sample;
	char* next_sample;
	int result;

	result = 0;
	previous_sample = 0;
	if (sbs_BankManager != 0) {
		if (sample_name != 0) {
			for (sample_entry = ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p; sample_entry != 0;
				 sample_entry = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample) {
				if (strcmp(((SBS_SAMPLE_ENTRY*) sample_entry)->sample_name, sample_name) == 0) {
					if (previous_sample != 0) {
						((SBS_SAMPLE_ENTRY*) previous_sample)->next_sample =
							((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample;
					}
					else {
						((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p =
							((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample;
					}
					((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes -=
						((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes;
					m_FreeTracked(sample_entry);
					sbs_BankCount++;
					break;
				}
				previous_sample = sample_entry;
			}
		}
		else {
			sample_entry = ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p;
			while (sample_entry != 0) {
				next_sample = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample;
				((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes -=
					((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes;
				m_FreeTracked(sample_entry);
				sbs_BankCount++;
				sample_entry = next_sample;
			}
		}
	}
	else {
		result = -1;
	}
	return result;
}
