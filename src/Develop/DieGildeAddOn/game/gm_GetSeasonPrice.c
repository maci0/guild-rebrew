/* clang-format off */
#include "Develop/DieGildeAddOn/game/season_slots.h"


#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

#ifndef REBREW_SERVER
float eval_ObjektPreis2Credits(int, int);
#endif

/* ADDRESS: GOLDDETL 0x004f6b90 */
/* ADDRESS: GOLDDE 0x005089c0 */
float gm_GetSeasonPrice(int id, unsigned char a)
{
	int i;

	for (i = 0; i < 0x55; i++) {
		if (((MARKET_STOCK_SLOT*) (gm_MarketStockTable + a * 0x2a90))[i].objekt_id == id) {
			return ((MARKET_STOCK_SLOT*) (gm_MarketStockTable + a * 0x2a90))[i].price;
		}
	}
	return eval_ObjektPreis2Credits(id, 100);
}
