#include "client_game_tables.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif



/* ADDRESS: GOLDDE 0x0058c100 */
int gm_IsGebaeudeOpen(unsigned char* p, int* lo, int* hi)
{
	BUILDING_PROTOTYPE *t;
	int i;

	t = &((BUILDING_PROTOTYPE *)lpGebaeudePROT)[*p];
	for (i = 0; gm_BuildingHoursTable[i].key != 0; i++) {
		if (t->category == gm_BuildingHoursTable[i].key) {
			if (lo != 0) {
				*lo = gm_BuildingHoursTable[i].lo;
			}
			if (hi != 0) {
				*hi = gm_BuildingHoursTable[i].hi;
			}
			if (gm_GameTimeHour >= (unsigned short) gm_BuildingHoursTable[i].lo &&
			    gm_GameTimeHour < (unsigned short) gm_BuildingHoursTable[i].hi) {
				return 1;
			}
			return 0;
		}
	}
	return 1;
}
