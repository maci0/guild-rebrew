#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"

#if defined(REBREW_SERVERDE)
#define gm_MarketStockTable ((char*) &gm_MarketSlots)
#define gm_ActiveTownIndex g_current_season
#else
unsigned short gm_RandomMod(int n);
float eval_ObjektPreis2Credits(int id, int pct);
#endif
int cm_SendMarktSlotDelta(void* o, unsigned char who);

/* ADDRESS: GOLD 0x004ff450 */
/* ADDRESS: GOLDTL 0x00501fe0 */
/* ADDRESS: GOLDDETL 0x004ed620 */
void cm_SendRandomMarktSlotDelta(void)
{
	MARKET_STOCK_SLOT copy;
	MARKET_STOCK_SLOT* row;
	int n;
	int r;

	if (gm_RandomMod(2) == 0) {
		return;
	}
	for (n = gm_RandomMod(2); n > 0; n--) {
		r = gm_RandomMod(0x54);
		row = &((MARKET_STOCK_SLOT*) (gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90))[r];
		if (row->objekt_id != 0 && row->active != 0) {
			copy = *row;
			if (gm_RandomMod(1) != 0) {
				copy.price_factor = copy.basis * 1.5;
				copy.price = eval_ObjektPreis2Credits(row->objekt_id, 100) * 1.5;
			}
			else {
				copy.price_factor = copy.basis * 0.5;
				copy.price = eval_ObjektPreis2Credits(row->objekt_id, 100) * 0.5;
			}
			cm_SendMarktSlotDelta(&copy, gm_ActiveTownIndex);
		}
	}
}

#if defined(REBREW_SERVERDE)
#undef gm_ActiveTownIndex
#undef gm_MarketStockTable
#endif
