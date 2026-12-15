#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

char* sbs_FindSet(int);

/* ADDRESS: GOLDTL 0x00423a10 */
char* sbs_GetLastSetSample(int setNameAddress)
{
	char* setRecord;
	char* sampleEntry;

	sampleEntry = 0;
	setRecord = sbs_FindSet(setNameAddress);
	if (setRecord != 0) {
		sampleEntry = ((SBS_SET_RECORD*) setRecord)->first_sample.p;
		if (sampleEntry != 0) {
			while (((SBS_SAMPLE_ENTRY*) sampleEntry)->next_sample != 0) {
				sampleEntry = ((SBS_SAMPLE_ENTRY*) sampleEntry)->next_sample;
			}
		}
	}
	return sampleEntry;
}
