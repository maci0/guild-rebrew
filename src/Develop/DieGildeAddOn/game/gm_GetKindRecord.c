#include "client_game_tables.h"

/* ADDRESS: GOLDDE 0x004f33a0 */
int __cdecl gm_GetKindRecord(int idx, SeasonKindRecord* out)
{
	if (idx >= 10) {
		*out = gm_SeasonKindRecords[0];
		return 0;
	}
	*out = gm_SeasonKindRecords[idx];
	return 1;
}
