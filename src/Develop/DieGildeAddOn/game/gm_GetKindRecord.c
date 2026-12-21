#include "client_game_tables.h"

/* ADDRESS: GOLDDETL 0x004f33a0 */
/* ADDRESS: GOLDDE 0x005051d0 */
int gm_GetKindRecord(int idx, SeasonKindRecord* out)
{
	if (idx >= 10) {
		*out = gm_SeasonKindRecords[0];
		return 0;
	}
	*out = gm_SeasonKindRecords[idx];
	return 1;
}
