#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/nt_connection.h"
extern char gm_MarketRows[4][10896];
void gm_PackGameTime(int*, char*);
void gm_UpdateMarketStockSlots(int);
void cm_SendRandomMarktSlotDelta(int);
/* DATA TODO: native .data virtual-tail city table0x7e3fa0 stride0x2f4,
 * city outputs0x7d6a60 stride0x2a90, item records through0x2a90;
 * 0x6f1bc5 current city byte, 0x1460ae0 state int. */
/* ADDRESS: GOLD 0x004ff550 */
/* ADDRESS: GOLDDE 0x004ff550 */
void gm_UpdateCityMarketAndPrices(int town_index, int* time_source)
{
	unsigned char item_kind;
	char calendar[10];
	int* p;
	int market_row_offset;
	int _sr_i;
	int year, month, curve_row_offset, last_curve_index, year_index, lo, curve_year, population_demand, previousYear,
		slot_index;
	int curve_step_base = ((int) gm_TownTable + 0xb8);
	gm_PackGameTime(time_source, calendar);
	year = *(short*) (calendar + 2);
	last_curve_index = 0;
	month = calendar[1];
	curve_row_offset = town_index * 0x2f4;
	p = (int*) (curve_row_offset + ((int) gm_TownTable + 0x64));
	do {
		if (p[0] >= p[2]) {
			break;
		}
		++last_curve_index;
		p += 2;
	} while (last_curve_index < 9);
	if (last_curve_index >= 9) {
		last_curve_index = 9;
	}
	year_index = 0;
	if (last_curve_index > 0) {
		p = (int*) (curve_row_offset + ((int) gm_TownTable + 0x64));
		while (year_index < last_curve_index) {
			if (*p >= year) {
				break;
			}
			++year_index;
			p += 2;
		}
	}
	if (year_index >= last_curve_index - 1) {
		market_row_offset = town_index * 0x2a90;
		*(int*) (market_row_offset + ((int) gm_MarketRows)) =
			*(int*) (curve_row_offset + ((int) gm_TownTable + 0x60) + last_curve_index * 8);
	}
	else {
		_sr_i = year_index * 8;
		curve_year = *(int*) (curve_row_offset + ((int) gm_TownTable + 0x64) + _sr_i);
		if (year == curve_year) {
			market_row_offset = town_index * 0x2a90;
			*(int*) (market_row_offset + ((int) gm_MarketRows)) =
				(month + (year - curve_year) * 12) *
					(*(int*) (curve_row_offset + ((int) gm_TownTable + 0x70) + _sr_i) -
					 *(int*) (curve_row_offset + ((int) gm_TownTable + 0x68) + _sr_i)) /
					((*(int*) (curve_row_offset + ((int) gm_TownTable + 0x6c) + _sr_i) - curve_year) * 12) +
				*(int*) (curve_row_offset + ((int) gm_TownTable + 0x68) + _sr_i);
		}
		else if (year_index > 0) {
			market_row_offset = town_index * 0x2a90;
			previousYear = *(int*) (curve_row_offset + ((int) gm_TownTable + 0x5c) + _sr_i);
			*(int*) (market_row_offset + ((int) gm_MarketRows)) =
				(month + (year - previousYear) * 12) *
					(*(int*) (curve_row_offset + ((int) gm_TownTable + 0x68) + _sr_i) -
					 *(int*) (curve_row_offset + ((int) gm_TownTable + 0x60) + _sr_i)) /
					((curve_year - previousYear) * 12) +
				*(int*) (curve_row_offset + ((int) gm_TownTable + 0x60) + _sr_i);
		}
		else {
			market_row_offset = town_index * 0x2a90;
			*(int*) (market_row_offset + ((int) gm_MarketRows)) =
				*(int*) (curve_row_offset + ((int) gm_TownTable + 0x68));
		}
	}
	*(int*) (market_row_offset + ((int) gm_MarketRows)) = *(int*) (market_row_offset + ((int) gm_MarketRows + 0x4)) *
														  *(int*) (market_row_offset + ((int) gm_MarketRows)) / 1000;
	last_curve_index = 0;
	p = (int*) (curve_row_offset + ((int) gm_TownTable + 0xb4));
	do {
		if (p[0] >= p[2]) {
			break;
		}
		++last_curve_index;
		p += 2;
	} while (last_curve_index < 9);
	if (last_curve_index >= 9) {
		last_curve_index = 9;
	}
	year_index = 0;
	if (last_curve_index > 0) {
		p = (int*) (curve_row_offset + ((int) gm_TownTable + 0xb4));
		while (year_index < last_curve_index) {
			if (*p >= year) {
				break;
			}
			++year_index;
			p += 2;
		}
	}
	if (year_index >= last_curve_index - 1) {
		*(int*) (market_row_offset + ((int) gm_MarketRows + 0x8)) =
			*(int*) (curve_row_offset + ((int) gm_TownTable + 0xb0) + last_curve_index * 8);
	}
	else {
		curve_year = *(int*) (curve_row_offset + ((int) gm_TownTable + 0xb4) + year_index * 8);
		if (year == curve_year) {
			*(int*) (market_row_offset + ((int) gm_MarketRows + 0x8)) =
				(month + (year - curve_year) * 12) *
					(*(int*) (curve_row_offset + ((int) gm_TownTable + 0xc0) + year_index * 8) -
					 *(int*) (curve_row_offset + ((int) gm_TownTable + 0xb8) + year_index * 8)) /
					((*(int*) (curve_row_offset + ((int) gm_TownTable + 0xbc) + year_index * 8) - curve_year) * 12) +
				*(int*) (curve_row_offset + ((int) gm_TownTable + 0xb8) + year_index * 8);
		}
		else if (year_index > 0) {
			previousYear = *(int*) (curve_row_offset + ((int) gm_TownTable + 0xac) + year_index * 8);
			*(int*) (market_row_offset + ((int) gm_MarketRows + 0x8)) =
				(month + (year - previousYear) * 12) *
					(*(int*) (curve_row_offset + curve_step_base + year_index * 8) -
					 *(int*) (curve_row_offset + ((int) gm_TownTable + 0xb0) + year_index * 8)) /
					((curve_year - previousYear) * 12) +
				*(int*) (curve_row_offset + ((int) gm_TownTable + 0xb0) + year_index * 8);
		}
		else {
			*(int*) (market_row_offset + ((int) gm_MarketRows + 0x8)) =
				*(int*) (curve_row_offset + ((int) gm_TownTable + 0xb8));
		}
	}
	*(int*) (market_row_offset + ((int) gm_MarketRows + 0x8)) =
		*(int*) (market_row_offset + ((int) gm_MarketRows + 0xc)) *
		*(int*) (market_row_offset + ((int) gm_MarketRows + 0x8)) / 1000;
	slot_index = 0;
	p = (int*) (market_row_offset + ((int) gm_MarketStockTable + 0x30));
	for (; slot_index < 0x55; ++slot_index, p += 0x20) {
		item_kind = *(unsigned char*) ((unsigned char*) g_item_def_table + *(unsigned short*) (p - 12) * 64 +
									   *(unsigned short*) (p - 12));
		if (item_kind != 0x17 && item_kind != 0x25) {
			population_demand = gm_CalcTownSlotTargetStock(town_index, slot_index);
			*(float*) (p - 4) = (((double) population_demand - *(float*) (p - 4)) * 0.5 + *(float*) (p - 4));
		}
		if (town_index == gm_ActiveTownIndex) {
			p[1] = gm_CalcTownSlotProductionSupply(town_index, slot_index);
		}
		else {
			p[1] = p[0];
		}
		*(float*) (p + 2) = gm_CalcMarketSlotPrice(town_index, slot_index);
		if (*(char*) (p + 4)) {
			*(float*) (p - 4) = p[1];
		}
		p[-8] = 0;
		p[-7] = 0;
		p[-5] = 0;
		p[-6] = 0;
	}
	if (nt_ClientSocket == -1) {
		gm_UpdateMarketStockSlots(town_index);
		cm_SendRandomMarktSlotDelta(town_index);
	}
}
