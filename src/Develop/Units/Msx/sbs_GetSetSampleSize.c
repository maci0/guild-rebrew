#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"

/* ADDRESS: GOLDTL 0x00423d20 */
int sbs_GetSetSampleSize(int set_id, int name)
{
	int r;
	SBS_SAMPLE_ENTRY* sample_entry;

	r = 0;
	sample_entry = (SBS_SAMPLE_ENTRY*) sbs_FindSetSample(set_id, (const char*) name);
	if (sample_entry != 0) {
		r = sample_entry->file_size_bytes;
	}
	return r;
}
