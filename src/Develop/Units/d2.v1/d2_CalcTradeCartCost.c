/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

typedef struct {
	int id;
	int pad4[3];
	int h;
	char pad14[0x24];
} TRADE_CART_SLOT;
/* SIZE 0x38 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Slot_778da0 d2_TradeCartUiSlots[8];
extern Slot_778da0 d2_StockUiSlots[16];
extern double dbl_1_1;
extern int d2_PendingTradeCartCostDelta;

int d2_GetControlValue(int);
float gm_GetSeasonPrice(int id, unsigned char a);

/* ADDRESS: GOLDDETL 0x0059cf50 */
/* ADDRESS: GOLDDE 0x005af010 */
void d2_CalcTradeCartCost(unsigned char* building, int unused, int mode)
{
	float sum;
	BUILDING_PROTOTYPE* rec;
	int kind;
	int i;
	int n;
	float v;

	sum = 0.0f;
	rec = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building];
	if (*building == 0x47) {
		kind = *(int*) (building + 0x65);
	}
	else {
		kind = gm_ActiveTownIndex;
	}
	for (i = 0; i < 8; i++) {
		if (((TRADE_CART_SLOT*) d2_TradeCartUiSlots)[i].h != -1 &&
			d2_GetControlValue(((TRADE_CART_SLOT*) d2_TradeCartUiSlots)[i].h) != 0) {
			n = d2_GetControlValue(((TRADE_CART_SLOT*) d2_TradeCartUiSlots)[i].h);
			if (n != 0) {
				if (rec->category == 10) {
					v = (gm_GetSeasonPrice(((TRADE_CART_SLOT*) d2_TradeCartUiSlots)[i].id, (char) kind) * dbl_1_1);
				}
				else {
					v = gm_GetSeasonPrice(((TRADE_CART_SLOT*) d2_TradeCartUiSlots)[i].id, (char) kind) *
						*(float*) (building + 0x49);
				}
				if (mode == 2 || mode == 4) {
					v = gm_GetSeasonPrice(((TRADE_CART_SLOT*) d2_TradeCartUiSlots)[i].id, building[0x65]);
				}
				sum += n * v;
			}
		}
	}
	for (i = 0; i < 16; i++) {
		if (((TRADE_CART_SLOT*) d2_StockUiSlots)[i].h != -1 &&
			d2_GetControlValue(((TRADE_CART_SLOT*) d2_StockUiSlots)[i].h) != 0) {
			n = d2_GetControlValue(((TRADE_CART_SLOT*) d2_StockUiSlots)[i].h);
			if (n != 0) {
				if (rec->category == 10) {
					v = (gm_GetSeasonPrice(((TRADE_CART_SLOT*) d2_StockUiSlots)[i].id, (char) kind) * dbl_1_1);
				}
				else {
					v = gm_GetSeasonPrice(((TRADE_CART_SLOT*) d2_StockUiSlots)[i].id, (char) kind) *
						*(float*) (building + 0x49);
				}
				if (mode == 2 || mode == 4) {
					v = gm_GetSeasonPrice(((TRADE_CART_SLOT*) d2_StockUiSlots)[i].id, building[0x65]);
				}
				sum += n * v;
			}
		}
	}
	d2_PendingTradeCartCostDelta = -sum;
}
