#include "Develop/Units/Msx/sbs_sample_entry.h"

char* sbs_FindRootSample(char* s);

/* ADDRESS: GOLDTL 0x00423cc0 */
int sbs_GetSetFileSize(char* s)
{
	int r = 0;
	SBS_SAMPLE_ENTRY* sample_entry;

	sample_entry = (SBS_SAMPLE_ENTRY*) sbs_FindRootSample(s);
	if (sample_entry != 0) {
		r = sample_entry->file_size_bytes;
	}
	return r;
}
