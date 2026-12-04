#include "client_game_tables.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


extern unsigned short gm_GameTimeHour;

/* ADDRESS: GOLDDE 0x0058c100 */
int __cdecl gm_IsGebaeudeOpen(unsigned char* p, int* lo, int* hi)
{
	BUILDING_PROTOTYPE *t;
	int i;

	t = &((BUILDING_PROTOTYPE *)lpGebaeudePROT)[*p];
	for (i = 0; g_6aa0b0[i].key != 0; i++) {
		if (t->category == g_6aa0b0[i].key) {
			if (lo != 0) {
				*lo = g_6aa0b0[i].lo;
			}
			if (hi != 0) {
				*hi = g_6aa0b0[i].hi;
			}
			if (gm_GameTimeHour >= (unsigned short) g_6aa0b0[i].lo &&
			    gm_GameTimeHour < (unsigned short) g_6aa0b0[i].hi) {
				return 1;
			}
			return 0;
		}
	}
	return 1;
}
