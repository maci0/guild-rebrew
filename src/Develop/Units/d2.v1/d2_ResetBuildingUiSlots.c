


typedef struct
{
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
} Pair;
/* SIZE 0x14 */

typedef struct
{
	int x0;
	int a[4];
	int b[4];
	int x24;
	int x28;
	int c[4];
	int d[4];
	int x4c;
	int x50;
	int x54;
} Panel;
/* SIZE 0x58 */

#include "Develop/client_types.h"
typedef Slot_778da0 Slot;
/* SIZE 0x38 */

extern Pair g_778d48[4];
extern Pair d2_WareOutputLanes[2];
extern Panel d2_ProductionPanels[16];
extern int d2_ProduktionCategoryFilter;
extern Slot d2_WareProdSlots[16];
extern Slot_778da0 d2_StockUiSlots[16];
extern Slot_778da0 d2_TradeCartUiSlots[16];

/* ADDRESS: GOLDDE 0x00579e00 */
void d2_ResetBuildingUiSlots(void)
{
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		g_778d48[i].x0 = -1;
		g_778d48[i].x8 = -1;
	}
	for (i = 0; i < 2; i++) {
		d2_WareOutputLanes[i].x0 = 0;
		d2_WareOutputLanes[i].x8 = -1;
	}
	for (i = 0; i < 16; i++) {
		d2_ProductionPanels[i].x0 = 0;
		for (j = 0; j < 4; j++) {
			d2_ProductionPanels[i].a[j] = 0;
			d2_ProductionPanels[i].b[j] = -1;
		}
		d2_ProductionPanels[i].x24 = 16;
		d2_ProductionPanels[i].x28 = i * 120 + 8;
		d2_ProductionPanels[i].c[0] = -1;
		d2_ProductionPanels[i].c[1] = -1;
		d2_ProductionPanels[i].c[2] = -1;
		d2_ProductionPanels[i].c[3] = -1;
		for (j = 0; j < 4; j++) {
			d2_ProductionPanels[i].d[j] = -1;
		}
		d2_ProductionPanels[i].x4c = -1;
	}
	d2_ProduktionCategoryFilter = 0;
	for (i = 0; i < 16; i++) {
		d2_WareProdSlots[i].x0 = 0;
		d2_WareProdSlots[i].x4 = -1;
		d2_WareProdSlots[i].x8 = 26;
		d2_WareProdSlots[i].xc = i * 69 + 16;
		d2_WareProdSlots[i].x10 = -1;
		d2_WareProdSlots[i].x14 = -1;
		d2_WareProdSlots[i].x18 = -1;
		d2_WareProdSlots[i].x1c = -1;
		d2_WareProdSlots[i].x28 = -1;
		d2_WareProdSlots[i].x20 = -1;
		d2_WareProdSlots[i].x24 = -1;
		d2_WareProdSlots[i].x34 = -1;
	}
	for (i = 0; i < 16; i++) {
		d2_StockUiSlots[i].x0 = 0;
		d2_StockUiSlots[i].x4 = -1;
		d2_StockUiSlots[i].x8 = i % 4 * 64 + 16;
		d2_StockUiSlots[i].xc = i / 4 * 64 + 16;
		d2_StockUiSlots[i].x10 = -1;
		d2_StockUiSlots[i].x14 = -1;
		d2_StockUiSlots[i].x18 = -1;
		d2_StockUiSlots[i].x1c = -1;
		d2_StockUiSlots[i].x28 = -1;
		d2_StockUiSlots[i].x20 = -1;
		d2_StockUiSlots[i].x24 = -1;
		d2_StockUiSlots[i].x34 = -1;
	}
	for (i = 0; i < 16; i++) {
		d2_TradeCartUiSlots[i].x0 = 0;
		d2_TradeCartUiSlots[i].x4 = -1;
		d2_TradeCartUiSlots[i].x8 = i % 4 * 64 + 16;
		d2_TradeCartUiSlots[i].xc = i / 4 * 64 + 208;
		d2_TradeCartUiSlots[i].x10 = -1;
		d2_TradeCartUiSlots[i].x14 = -1;
		d2_TradeCartUiSlots[i].x18 = -1;
		d2_TradeCartUiSlots[i].x1c = -1;
		d2_TradeCartUiSlots[i].x28 = -1;
		d2_TradeCartUiSlots[i].x20 = -1;
		d2_TradeCartUiSlots[i].x24 = -1;
		d2_TradeCartUiSlots[i].x34 = -1;
	}
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_779160[2904];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_7791a0[1344];
unsigned char _dpad_779720[384];
unsigned char _dpad_7798a8[24];
unsigned char _dpad_779900[832];
unsigned char _dpad_779c44[39];
unsigned char _dpad_779c73[15];
unsigned char _dpad_779c83[53];
#endif
