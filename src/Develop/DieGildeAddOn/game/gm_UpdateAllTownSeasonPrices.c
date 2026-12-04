#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct
{
	char used;
	char pad[0x2f3];
} TOWN_RECORD_2F4;
// SIZE 0x2f4

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;


/* ADDRESS: GOLDDE 0x004ecd00 */
void __cdecl gm_UpdateAllTownSeasonPrices(void)
{
	int i;

	for (i = 0; i < 4; i++) {
		if (((TOWN_RECORD_2F4*)gm_TownTable)[i].used == 0) {
			break;
		}
		gm_UpdateTownSeasonPrices(i, ((char*)&gm_GameTime));
	}
}
