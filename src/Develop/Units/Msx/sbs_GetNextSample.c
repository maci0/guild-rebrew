#include "Develop/Units/Msx/sbs_sample_entry.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x00424790 */
char* sbs_GetNextSample(char* sample, char* name_buffer, int buffer_size)
{
	if (sample != 0) {
		sample = ((SBS_SAMPLE_ENTRY*) sample)->next_sample;
		if (sample != 0) {
			strncpy(name_buffer, sample, buffer_size);
		}
	}
	return sample;
}
