#include "Develop/DieGildeAddOn/game/game_data.h"
char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_FindNextFilteredEntity(void);

/* Sums the four group scores of city row a0, column a1, and scales by
 * rate/base unless the rate compares equal or unordered. */
extern float flt_0_0;
/* ADDRESS: GOLD 0x004ff950 */
int gm_CalcMarketEntityDemand(int town_index, int slot_index)
{
	char* market_slot;
	char* demand_entry;
	int demand;
	int entry_index;
	char* matching_building;

	demand = 0;
	market_slot = gm_MarketStockTable + town_index * 0x2a90 + slot_index * 0x80;
	demand_entry = market_slot + 0x40;
	if (*demand_entry == 0) {
		return 0;
	}
	for (entry_index = 0; entry_index < 4; entry_index++) {
		if (*demand_entry != 0) {
			matching_building = gm_StartFilteredEntitySearch(1, 5, (unsigned char) *demand_entry);
			while (matching_building != 0) {
				demand = (demand + *(float*) (demand_entry + 4));
				matching_building = gm_FindNextFilteredEntity();
			}
		}
		demand_entry += 8;
	}
	demand = ((float) demand * *(double*) 0x5eb7e8);
	if (*(float*) (market_slot + 0x24) != flt_0_0) {
		demand = ((*(float*) (market_slot + 0x24) / *(float*) (market_slot + 0x20)) * demand);
	}
	return demand;
}
