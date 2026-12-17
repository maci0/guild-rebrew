/* Recomputes the wage/price curves of one town row: each curve is a list of
 * (value, year) points in gm_SeasonCurveTable; the current date (from the given time
 * source) selects and interpolates a segment by month, the result is scaled by
 * the row's factor, and then every goods cell of the row is refreshed. */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
typedef struct {
	int val;
	int key;
} CurvePt;

/* SIZE 0x2f4 */
typedef struct {
	CurvePt a[10];
	CurvePt b[10];
	char pad[0x2f4 - 0xa0];
} CurveRow;

#include "Develop/DieGildeAddOn/game/season_slots.h"

typedef struct {
	char day;
	char month;
	short year;
	char b4;
	char b5;
	short x6;
	short x8;
} Stamp;

extern CurveRow gm_SeasonCurveTable[];
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"

void gm_PackGameTime(char*, Stamp*);
void cm_SendRandomMarktSlotDelta(int);

/* ADDRESS: GOLDTL 0x005020e0 */
/* ADDRESS: GOLDDETL 0x004ed720 */
void gm_UpdateTownSeasonPrices(int town_index, char* time_source)
{
	Stamp stamp;
	int year;
	int last_curve_index;
	int year_index;
	int slot_index;
	int curve_value;
	int item_prototype_address;
	int unscaled_curve_value;
	char item_kind;

	gm_PackGameTime(time_source, &stamp);
	year = stamp.year;

	for (last_curve_index = 0; last_curve_index < 9; last_curve_index++) {
		if (((CurveRow*) 0x8680c0)[town_index].a[last_curve_index].key >=
			((CurveRow*) 0x8680c0)[town_index].a[last_curve_index + 1].key) {
			break;
		}
	}
	if (last_curve_index >= 9) {
		last_curve_index = 9;
	}
	for (year_index = 0; year_index < last_curve_index; year_index++) {
		if (((CurveRow*) 0x8680c0)[town_index].a[year_index].key >= year) {
			break;
		}
	}
	if (year_index >= last_curve_index - 1) {
		*(int*) ((char*) 0x85ab80 + town_index * 0x2a90) = ((CurveRow*) 0x8680c0)[town_index].a[last_curve_index].val;
	}
	else if (year == ((CurveRow*) 0x8680c0)[town_index].a[year_index].key) {
		curve_value = (stamp.month + (year - ((CurveRow*) 0x8680c0)[town_index].a[year_index].key) * 12) *
						  (((CurveRow*) 0x8680c0)[town_index].a[year_index + 2].val -
						   ((CurveRow*) 0x8680c0)[town_index].a[year_index + 1].val) /
						  ((((CurveRow*) 0x8680c0)[town_index].a[year_index + 1].key -
							((CurveRow*) 0x8680c0)[town_index].a[year_index].key) *
						   12) +
					  ((CurveRow*) 0x8680c0)[town_index].a[year_index + 1].val;
		*(int*) ((char*) 0x85ab80 + town_index * 0x2a90) = curve_value;
	}
	else if (year_index > 0) {
		curve_value = (stamp.month + (year - ((CurveRow*) 0x8680c0)[town_index].a[year_index - 1].key) * 12) *
						  (((CurveRow*) 0x8680c0)[town_index].a[year_index + 1].val -
						   ((CurveRow*) 0x8680c0)[town_index].a[year_index].val) /
						  ((((CurveRow*) 0x8680c0)[town_index].a[year_index].key -
							((CurveRow*) 0x8680c0)[town_index].a[year_index - 1].key) *
						   12) +
					  ((CurveRow*) 0x8680c0)[town_index].a[year_index].val;
		*(int*) ((char*) 0x85ab80 + town_index * 0x2a90) = curve_value;
	}
	else {
		*(int*) ((char*) 0x85ab80 + town_index * 0x2a90) = ((CurveRow*) 0x8680c0)[town_index].a[1].val;
	}
	unscaled_curve_value = *(int*) ((char*) 0x85ab80 + town_index * 0x2a90);
	*(int*) ((char*) 0x85ab80 + town_index * 0x2a90) =
		*(int*) ((char*) 0x85ab84 + town_index * 0x2a90) * unscaled_curve_value / 1000;

	for (last_curve_index = 0; last_curve_index < 9; last_curve_index++) {
		if (((CurveRow*) 0x8680c0)[town_index].b[last_curve_index].key >=
			((CurveRow*) 0x8680c0)[town_index].b[last_curve_index + 1].key) {
			break;
		}
	}
	if (last_curve_index >= 9) {
		last_curve_index = 9;
	}
	for (year_index = 0; year_index < last_curve_index; year_index++) {
		if (((CurveRow*) 0x8680c0)[town_index].b[year_index].key >= year) {
			break;
		}
	}
	if (year_index >= last_curve_index - 1) {
		*(int*) ((char*) 0x85ab88 + town_index * 0x2a90) = ((CurveRow*) 0x8680c0)[town_index].b[last_curve_index].val;
	}
	else {
		if (year == ((CurveRow*) 0x8680c0)[town_index].b[year_index].key) {
			curve_value = (stamp.month + (year - ((CurveRow*) 0x8680c0)[town_index].b[year_index].key) * 12) *
							  (((CurveRow*) 0x8680c0)[town_index].b[year_index + 2].val -
							   ((CurveRow*) 0x8680c0)[town_index].b[year_index + 1].val) /
							  ((((CurveRow*) 0x8680c0)[town_index].b[year_index + 1].key -
								((CurveRow*) 0x8680c0)[town_index].b[year_index].key) *
							   12) +
						  ((CurveRow*) 0x8680c0)[town_index].b[year_index + 1].val;
		}
		else if (year_index > 0) {
			curve_value = (stamp.month + (year - ((CurveRow*) 0x8680c0)[town_index].b[year_index - 1].key) * 12) *
							  (((CurveRow*) 0x8680c0)[town_index].b[year_index + 1].val -
							   ((CurveRow*) 0x8680c0)[town_index].b[year_index].val) /
							  ((((CurveRow*) 0x8680c0)[town_index].b[year_index].key -
								((CurveRow*) 0x8680c0)[town_index].b[year_index - 1].key) *
							   12) +
						  ((CurveRow*) 0x8680c0)[town_index].b[year_index].val;
		}
		else {
			curve_value = ((CurveRow*) 0x8680c0)[town_index].b[1].val;
		}
		*(int*) ((char*) 0x85ab88 + town_index * 0x2a90) = curve_value;
	}
	unscaled_curve_value = *(int*) ((char*) 0x85ab88 + town_index * 0x2a90);
	*(int*) ((char*) 0x85ab88 + town_index * 0x2a90) =
		*(int*) ((char*) 0x85ab8c + town_index * 0x2a90) * unscaled_curve_value / 1000;
	for (slot_index = 0; slot_index < 85; slot_index++) {
		item_prototype_address =
			(int) lpObjektePROT + gm_SeasonTable[town_index].slots[slot_index].objekt_id * sizeof(OBJECT_PROTOTYPE);
		item_kind = *(char*) item_prototype_address;
		if (item_kind != 0x17 && item_kind != 0x25) {
			gm_SeasonTable[town_index].slots[slot_index].basis_stock =
				(((double) gm_CalcTownSlotTargetStock(town_index, slot_index) -
				  gm_SeasonTable[town_index].slots[slot_index].basis_stock) *
					 0.5 +
				 gm_SeasonTable[town_index].slots[slot_index].basis_stock);
		}
		if (town_index == gm_ActiveTownIndex) {
			gm_SeasonTable[town_index].slots[slot_index].production_supply =
				gm_CalcTownSlotProductionSupply(town_index, slot_index);
		}
		else {
			gm_SeasonTable[town_index].slots[slot_index].production_supply =
				gm_SeasonTable[town_index].slots[slot_index].supply_stock;
		}
		gm_SeasonTable[town_index].slots[slot_index].price = gm_CalcMarketSlotPrice(town_index, slot_index);
		if (gm_SeasonTable[town_index].slots[slot_index].entries[0].kind) {
			gm_SeasonTable[town_index].slots[slot_index].basis_stock =
				gm_SeasonTable[town_index].slots[slot_index].production_supply;
		}
		gm_SeasonTable[town_index].slots[slot_index].unk_10 = 0;
		gm_SeasonTable[town_index].slots[slot_index].unk_14 = 0;
		gm_SeasonTable[town_index].slots[slot_index].unk_1c = 0;
		gm_SeasonTable[town_index].slots[slot_index].unk_18 = 0;
	}
	if (nt_ClientSocket == -1) {
		gm_UpdateMarketStockSlots(town_index);
		cm_SendRandomMarktSlotDelta(town_index);
	}
}
