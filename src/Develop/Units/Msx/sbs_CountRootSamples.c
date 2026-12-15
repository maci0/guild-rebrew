#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

/* ADDRESS: GOLDTL 0x004246c0 */
int sbs_CountRootSamples(void)
{
	char* entry;
	int sample_count;

	sample_count = 0;
	entry = (char*) sbs_BankManager;
	entry = ((SBS_SET_RECORD*) entry)->first_sample.p;
	while (entry != 0) {
		entry = ((SBS_SAMPLE_ENTRY*) entry)->next_sample;
		sample_count++;
	}
	return sample_count;
}
