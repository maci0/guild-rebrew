#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

/* ADDRESS: GOLDTL 0x004239e0 */
int* sbs_GetLastRootSample(void)
{
	int* p;
	int* result;

	result = 0;
	p = (int*) sbs_BankManager;
	if (p != 0) {
		result = (int*) ((SBS_SET_RECORD*) p)->first_sample.p;
		if (result != 0) {
			while (((SBS_SAMPLE_ENTRY*) result)->next_sample != 0) {
				result = (int*) ((SBS_SAMPLE_ENTRY*) result)->next_sample;
			}
		}
	}
	return result;
}
