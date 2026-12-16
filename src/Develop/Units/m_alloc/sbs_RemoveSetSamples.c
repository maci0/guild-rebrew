#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
char* sbs_FindSet(char* set_name);

/* ADDRESS: GOLDTL 0x00424130 */
int sbs_RemoveSetSamples(char* set_name, char* sample_name)
{
	SBS_SET_RECORD* sample_set;
	SBS_SAMPLE_ENTRY* sample_entry;
	SBS_SAMPLE_ENTRY* previous_sample;
	char* next_sample;
	int result;

	result = 0;
	previous_sample = 0;
	sample_set = (SBS_SET_RECORD*) sbs_FindSet(set_name);
	if (sample_set != 0) {
		if (sample_name != 0) {
			for (sample_entry = (SBS_SAMPLE_ENTRY*) sample_set->first_sample.p; sample_entry != 0;
				 sample_entry = (SBS_SAMPLE_ENTRY*) sample_entry->next_sample) {
				if (strcmp(sample_entry->sample_name, sample_name) == 0) {
					if (previous_sample != 0) {
						previous_sample->next_sample = sample_entry->next_sample;
					}
					else {
						sample_set->first_sample.p = sample_entry->next_sample;
					}
					sample_set->total_sample_file_bytes -= sample_entry->file_size_bytes;
					((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes -= sample_entry->file_size_bytes;
					m_FreeTracked(sample_entry);
					sbs_BankCount++;
					break;
				}
				previous_sample = sample_entry;
			}
		}
		else {
			sample_entry = (SBS_SAMPLE_ENTRY*) sample_set->first_sample.p;
			while (sample_entry != 0) {
				next_sample = sample_entry->next_sample;
				sample_set->total_sample_file_bytes -= sample_entry->file_size_bytes;
				((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes -= sample_entry->file_size_bytes;
				m_FreeTracked(sample_entry);
				sbs_BankCount++;
				sample_entry = (SBS_SAMPLE_ENTRY*) next_sample;
			}
			sample_set->first_sample.p = 0;
		}
	}
	else {
		result = -1;
	}
	return result;
}
