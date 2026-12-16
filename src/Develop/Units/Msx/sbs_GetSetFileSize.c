#include "Develop/Units/Msx/sbs_sample_entry.h"

char* sbs_FindRootSample(char* sample_name);

/* ADDRESS: GOLDTL 0x00423cc0 */
int sbs_GetSetFileSize(char* sample_name)
{
	int file_size = 0;
	SBS_SAMPLE_ENTRY* sample_entry;

	sample_entry = (SBS_SAMPLE_ENTRY*) sbs_FindRootSample(sample_name);
	if (sample_entry != 0) {
		file_size = sample_entry->file_size_bytes;
	}
	return file_size;
}
