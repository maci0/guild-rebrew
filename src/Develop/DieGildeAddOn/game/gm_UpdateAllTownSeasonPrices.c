/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	char used;
	char pad[0x2f3];
} TOWN_RECORD_2F4;
/* SIZE 0x2f4 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLDDETL 0x004ecd00 */
void gm_UpdateAllTownSeasonPrices(void)
{
	int i;

	for (i = 0; i < 4; i++) {
		if (((TOWN_RECORD_2F4*) gm_TownTable)[i].used == 0) {
			break;
		}
		gm_UpdateTownSeasonPrices(i, ((char*) &gm_GameTime));
	}
}
