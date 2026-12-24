#define OBJECT_PROTOTYPE_DECLARE_ITEM_TABLE_CHAR_POINTER
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
extern char gm_MarketRows[4][10896];

/* ADDRESS: GOLD 0x004ff8c0 */
/* ADDRESS: GOLDDE 0x004ff8c0 */
int gm_CalcTownSlotTargetStock(int town_index, int slot_index)
{
	unsigned short item_id;
	OBJECT_PROTOTYPE* item_prototype;

	item_id = *(unsigned short*) (gm_MarketStockTable + town_index * 0x2a90 + slot_index * 0x80);
	item_prototype = &((OBJECT_PROTOTYPE*) g_item_def_table)[item_id];
	if ((*(char*) &item_prototype->kind) == 0x17 || (*(char*) &item_prototype->kind) == 0x25) {
		return 0;
	}
	if (town_index == 0) {
		return (
			gm_CityPopulation * *(float*) ((char*) ((char*) gm_MarketStockTable + 0x8) + slot_index * 0x80) * 0.0025 +
			0.5
		);
	}
	return (
		*(int*) ((char*) gm_MarketRows + town_index * 0x2a90) *
		*(float*) ((char*) ((char*) gm_MarketStockTable + 0x8) + town_index * 0x2a90 + slot_index * 0x80) * 0.0005
	);
}
