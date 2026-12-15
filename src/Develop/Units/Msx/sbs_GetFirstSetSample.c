#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>
SBS_SET_RECORD* sbs_FindSet(char*);

/* ADDRESS: GOLDTL 0x004247c0 */
char* sbs_GetFirstSetSample(char* setName, char* outputBuffer, int bufferSize)
{
	char* firstSample = 0;
	SBS_SET_RECORD* setRecord;
	char* sampleEntry;

	if (sbs_BankManager != 0) {
		setRecord = sbs_FindSet(setName);
		if (setRecord != 0) {
			sampleEntry = setRecord->first_sample.p;
			if (sampleEntry != 0) {
				strncpy(outputBuffer, sampleEntry, bufferSize);
				firstSample = sampleEntry;
			}
		}
	}
	return firstSample;
}
