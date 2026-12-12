#include "Develop/DieGildeAddOn/game/season_slots.h"


/* SIZE 0x80 */
typedef struct {
	unsigned short id;
	char pad2[2];
	int active;
	char pad8[0x20 - 8];
	float base;
	float price;
	char pad28[0x38 - 0x28];
	float value;
	char pad3c[0x80 - 0x3c];
} Offer;

#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_SERVERDE)
#define gm_MarketStockTable ((char*)&g_slot_array)
#define gm_ActiveTownIndex g_current_season
#else
unsigned short gm_RandomMod(int n);
float eval_ObjektPreis2Credits(int id, int pct);
#endif
int cm_SendMarktSlotDelta(void* o, unsigned char who);

/* ADDRESS: GOLD 0x004ff450 */
/* ADDRESS: GOLDTL 0x00501fe0 */
/* ADDRESS: GOLDDE 0x004ed620 */
void cm_SendRandomMarktSlotDelta(void)
{
	Offer copy;
	Offer* row;
	int n;
	int r;

	if (gm_RandomMod(2) == 0) {
		return;
	}
	for (n = gm_RandomMod(2); n > 0; n--) {
		r = gm_RandomMod(0x54);
		row = (Offer*)&((MARKET_STOCK_SLOT*)(gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90))[r];
		if (((MARKET_STOCK_SLOT*)row)->objekt_id != 0 && ((MARKET_STOCK_SLOT*)row)->active != 0) {
			copy = *row;
			if (gm_RandomMod(1) != 0) {
				copy.price = copy.base * 1.5;
				copy.value = (eval_ObjektPreis2Credits(((MARKET_STOCK_SLOT*)row)->objekt_id, 100) * 1.5);
			} else {
				copy.price = copy.base * 0.5;
				copy.value = (eval_ObjektPreis2Credits(((MARKET_STOCK_SLOT*)row)->objekt_id, 100) * 0.5);
			}
			cm_SendMarktSlotDelta(&copy, gm_ActiveTownIndex);
		}
	}
}

#if defined(REBREW_SERVERDE)
#undef gm_ActiveTownIndex
#undef gm_MarketStockTable
#endif
