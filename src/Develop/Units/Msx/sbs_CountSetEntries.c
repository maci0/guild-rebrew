#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"
SBS_SET_RECORD* sbs_FindSet(char*);

/* ADDRESS: GOLDTL 0x00424700 */
int sbs_CountSetEntries(char* setName)
{
	int entryCount;
	SBS_SET_RECORD* setRecord;
	char* currentNode;

	entryCount = 0;
	if (setName != 0) {
		setRecord = sbs_FindSet(setName);
		if (setRecord != 0) {
			for (currentNode = setRecord->first_sample.p; currentNode != 0;
				 currentNode = ((SBS_SAMPLE_ENTRY*) currentNode)->next_sample) {
				entryCount++;
			}
		}
	}
	else {
		for (currentNode = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p; currentNode != 0;
			 currentNode = ((SBS_SET_RECORD*) currentNode)->next_set.p) {
			entryCount += sbs_CountSetEntries(currentNode);
		}
	}
	return entryCount;
}
