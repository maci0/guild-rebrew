#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

/* ADDRESS: GOLDTL 0x004246c0 */
int sbs_CountRootSamples(void)
{
	char* p;
	int n;

	n = 0;
	p = (char*) sbs_BankManager;
	p = ((SBS_SET_RECORD*) p)->first_sample.p;
	while (p != 0) {
		p = ((SBS_SAMPLE_ENTRY*) p)->next_sample;
		n++;
	}
	return n;
}
