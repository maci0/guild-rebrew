#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"

/* ADDRESS: GOLDTL 0x00423d20 */
int sbs_GetSetSampleSize(int set_name_address, int sample_name_address)
{
	int file_size;
	SBS_SAMPLE_ENTRY* sample_entry;

	file_size = 0;
	sample_entry = (SBS_SAMPLE_ENTRY*) sbs_FindSetSample(set_name_address, (const char*) sample_name_address);
	if (sample_entry != 0) {
		file_size = sample_entry->file_size_bytes;
	}
	return file_size;
}
