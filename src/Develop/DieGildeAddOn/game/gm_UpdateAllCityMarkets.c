/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
/* gm_UpdateAllTownSeasonPrices -- walk 0x7e3f40..0x7e4b10 (stride 0x2f4); stop on a zero byte. */

int gm_UpdateCityMarketAndPrices(int, int);

/* ADDRESS: GOLDDE 0x004feb30 */
void gm_UpdateAllTownSeasonPrices(void)
{
	int i;
	int p;

	i = 0;
	p = (int) gm_TownTable;
	do {
		if (*(char*) p == 0) {
			break;
		}
		gm_UpdateCityMarketAndPrices(i, (int) &gm_CurrentYear);
		p += 0x2f4;
		i++;
	} while (p < ((int) gm_TownTable + 0xbd0));
}
