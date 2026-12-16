#include "Develop/Units/Msx/msx.h"

#include <string.h>

#pragma intrinsic(strlen, strcpy, strcat)

char* sbs_FindRootSample(int);

/* ADDRESS: GOLDTL 0x00423f60 */
int sbs_RenameRootSample(int sampleNameAddress, char* new_sample_name)
{
	char* dest;

	dest = sbs_FindRootSample(sampleNameAddress);
	if (dest != 0) {
		strcpy(dest, new_sample_name);
		return 0;
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x00423f90 */
int sbs_RenameSetSample(char* set_name, const char* sample_name, const char* new_sample_name)
{
	char name_buffer[0x100];
	char* sample_entry;
	int result;

	result = -1;
	sample_entry = sbs_GetFirstSetSample(set_name, name_buffer, 0x100);
	while (sample_entry != 0) {
		if (strcmp(sample_entry, sample_name) == 0) {
			strcpy(sample_entry, new_sample_name);
			result = 0;
			break;
		}
		sample_entry = sbs_GetNextSample(sample_entry, name_buffer, 0x100);
	}
	return result;
}
