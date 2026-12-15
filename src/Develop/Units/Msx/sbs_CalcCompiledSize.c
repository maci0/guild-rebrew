#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"

int sbs_CountRootSamples(void);
int sbs_CountSets(void);
int sbs_CountSetEntries(int);

/* ADDRESS: GOLDTL 0x00423960 */
int sbs_CalcCompiledSize(void)
{
	int compiled_size = 0;
	int root_sample_count;
	int set_count;
	int set_sample_entry_count;

	if ((int) sbs_BankManager != 0) {
		root_sample_count = sbs_CountRootSamples();
		set_count = sbs_CountSets();
		set_sample_entry_count = sbs_CountSetEntries(0);
		compiled_size = (root_sample_count + set_count) * 64 +
						(set_sample_entry_count + set_count + root_sample_count + 0x1b) * 12 +
						((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes;
	}
	return compiled_size;
}
