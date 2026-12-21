/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004eddc0 */
/* ADDRESS: GOLDDE 0x004ffbf0 */
float gm_CalcMarketSlotPriceByObjektId(int a, int id)
{
	int i;

	for (i = 0; i < 0x55; i++) {
		if (((MARKET_STOCK_SLOT*) (gm_MarketStockTable + a * 0x2a90))[i].objekt_id == id) {
			return gm_CalcMarketSlotPrice(a, i);
		}
	}
	return -1.0f;
}
