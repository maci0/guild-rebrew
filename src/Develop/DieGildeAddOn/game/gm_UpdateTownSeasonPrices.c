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
/* ADDRESS: GOLDDE 0x004ed720 */
void gm_UpdateTownSeasonPrices(int townRow, char* timeSource)
{
	Stamp stamp;
	int year;
	int n;
	int k;
	int i;
	int v;
	int pi;
	int sp;
	char kind;

	gm_PackGameTime(timeSource, &stamp);
	year = stamp.year;

	for (n = 0; n < 9; n++) {
		if (((CurveRow*) 0x8680c0)[townRow].a[n].key >= ((CurveRow*) 0x8680c0)[townRow].a[n + 1].key) {
			break;
		}
	}
	if (n >= 9) {
		n = 9;
	}
	for (k = 0; k < n; k++) {
		if (((CurveRow*) 0x8680c0)[townRow].a[k].key >= year) {
			break;
		}
	}
	if (k >= n - 1) {
		*(int*) ((char*) 0x85ab80 + townRow * 0x2a90) = ((CurveRow*) 0x8680c0)[townRow].a[n].val;
	}
	else if (year == ((CurveRow*) 0x8680c0)[townRow].a[k].key) {
		v = (stamp.month + (year - ((CurveRow*) 0x8680c0)[townRow].a[k].key) * 12) *
				(((CurveRow*) 0x8680c0)[townRow].a[k + 2].val - ((CurveRow*) 0x8680c0)[townRow].a[k + 1].val) /
				((((CurveRow*) 0x8680c0)[townRow].a[k + 1].key - ((CurveRow*) 0x8680c0)[townRow].a[k].key) * 12) +
			((CurveRow*) 0x8680c0)[townRow].a[k + 1].val;
		*(int*) ((char*) 0x85ab80 + townRow * 0x2a90) = v;
	}
	else if (k > 0) {
		v = (stamp.month + (year - ((CurveRow*) 0x8680c0)[townRow].a[k - 1].key) * 12) *
				(((CurveRow*) 0x8680c0)[townRow].a[k + 1].val - ((CurveRow*) 0x8680c0)[townRow].a[k].val) /
				((((CurveRow*) 0x8680c0)[townRow].a[k].key - ((CurveRow*) 0x8680c0)[townRow].a[k - 1].key) * 12) +
			((CurveRow*) 0x8680c0)[townRow].a[k].val;
		*(int*) ((char*) 0x85ab80 + townRow * 0x2a90) = v;
	}
	else {
		*(int*) ((char*) 0x85ab80 + townRow * 0x2a90) = ((CurveRow*) 0x8680c0)[townRow].a[1].val;
	}
	sp = *(int*) ((char*) 0x85ab80 + townRow * 0x2a90);
	*(int*) ((char*) 0x85ab80 + townRow * 0x2a90) = *(int*) ((char*) 0x85ab84 + townRow * 0x2a90) * sp / 1000;

	for (n = 0; n < 9; n++) {
		if (((CurveRow*) 0x8680c0)[townRow].b[n].key >= ((CurveRow*) 0x8680c0)[townRow].b[n + 1].key) {
			break;
		}
	}
	if (n >= 9) {
		n = 9;
	}
	for (k = 0; k < n; k++) {
		if (((CurveRow*) 0x8680c0)[townRow].b[k].key >= year) {
			break;
		}
	}
	if (k >= n - 1) {
		*(int*) ((char*) 0x85ab88 + townRow * 0x2a90) = ((CurveRow*) 0x8680c0)[townRow].b[n].val;
	}
	else {
		if (year == ((CurveRow*) 0x8680c0)[townRow].b[k].key) {
			v = (stamp.month + (year - ((CurveRow*) 0x8680c0)[townRow].b[k].key) * 12) *
					(((CurveRow*) 0x8680c0)[townRow].b[k + 2].val - ((CurveRow*) 0x8680c0)[townRow].b[k + 1].val) /
					((((CurveRow*) 0x8680c0)[townRow].b[k + 1].key - ((CurveRow*) 0x8680c0)[townRow].b[k].key) * 12) +
				((CurveRow*) 0x8680c0)[townRow].b[k + 1].val;
		}
		else if (k > 0) {
			v = (stamp.month + (year - ((CurveRow*) 0x8680c0)[townRow].b[k - 1].key) * 12) *
					(((CurveRow*) 0x8680c0)[townRow].b[k + 1].val - ((CurveRow*) 0x8680c0)[townRow].b[k].val) /
					((((CurveRow*) 0x8680c0)[townRow].b[k].key - ((CurveRow*) 0x8680c0)[townRow].b[k - 1].key) * 12) +
				((CurveRow*) 0x8680c0)[townRow].b[k].val;
		}
		else {
			v = ((CurveRow*) 0x8680c0)[townRow].b[1].val;
		}
		*(int*) ((char*) 0x85ab88 + townRow * 0x2a90) = v;
	}
	sp = *(int*) ((char*) 0x85ab88 + townRow * 0x2a90);
	*(int*) ((char*) 0x85ab88 + townRow * 0x2a90) = *(int*) ((char*) 0x85ab8c + townRow * 0x2a90) * sp / 1000;
	for (i = 0; i < 85; i++) {
		pi = (int) lpObjektePROT + gm_SeasonTable[townRow].slots[i].objekt_id * sizeof(OBJECT_PROTOTYPE);
		kind = *(char*) pi;
		if (kind != 0x17 && kind != 0x25) {
			gm_SeasonTable[townRow].slots[i].basis_stock =
				(((double) gm_CalcTownSlotTargetStock(townRow, i) - gm_SeasonTable[townRow].slots[i].basis_stock) *
					 0.5 +
				 gm_SeasonTable[townRow].slots[i].basis_stock);
		}
		if (townRow == gm_ActiveTownIndex) {
			gm_SeasonTable[townRow].slots[i].production_supply = gm_CalcTownSlotProductionSupply(townRow, i);
		}
		else {
			gm_SeasonTable[townRow].slots[i].production_supply = gm_SeasonTable[townRow].slots[i].supply_stock;
		}
		gm_SeasonTable[townRow].slots[i].price = gm_CalcMarketSlotPrice(townRow, i);
		if (gm_SeasonTable[townRow].slots[i].entries[0].kind) {
			gm_SeasonTable[townRow].slots[i].basis_stock = gm_SeasonTable[townRow].slots[i].production_supply;
		}
		gm_SeasonTable[townRow].slots[i].unk_10 = 0;
		gm_SeasonTable[townRow].slots[i].unk_14 = 0;
		gm_SeasonTable[townRow].slots[i].unk_1c = 0;
		gm_SeasonTable[townRow].slots[i].unk_18 = 0;
	}
	if (nt_ClientSocket == -1) {
		gm_UpdateMarketStockSlots(townRow);
		cm_SendRandomMarktSlotDelta(townRow);
	}
}
