#include "client_game_tables.h"

/* ADDRESS: GOLDDE 0x004f33a0 */
int __cdecl gm_GetKindRecord(int idx, SeasonKindRecord* out)
{
	if (idx >= 10) {
		*out = g_696560[0];
		return 0;
	}
	*out = g_696560[idx];
	return 1;
}
