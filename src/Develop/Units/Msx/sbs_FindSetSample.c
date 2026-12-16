#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>

char* sbs_FindSet(int set_name_address);

/* ADDRESS: GOLDTL 0x00423c50 */
char* sbs_FindSetSample(int set_name_address, const char* sample_name)
{
	char* sample_entry;
	char* sample_set;

	sample_entry = 0;
	sample_set = sbs_FindSet(set_name_address);
	if (sample_set != 0) {
		for (sample_entry = ((SBS_SET_RECORD*) sample_set)->first_sample.p; sample_entry != 0;
			 sample_entry = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample) {
			if (strcmp(sample_entry, sample_name) == 0) {
				break;
			}
		}
	}
	return sample_entry;
}
