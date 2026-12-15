#include "Develop/Units/Msx/sbs_set_record.h"

SBS_SET_RECORD* sbs_FindSet(int);
int sbs_CountSetEntries(int);

/* ADDRESS: GOLDTL 0x00423ce0 */
int sbs_CalcSetDataSize(int set_id)
{
	SBS_SET_RECORD* set_record;
	int result;

	result = 0;
	set_record = sbs_FindSet(set_id);
	if (set_record != 0) {
		result = set_record->total_sample_file_bytes + sbs_CountSetEntries(set_id) * 12;
	}
	return result;
}
