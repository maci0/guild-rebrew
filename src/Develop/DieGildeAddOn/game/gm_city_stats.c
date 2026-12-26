/* clang-format off */
#include <string.h>
/* clang-format on */

#pragma intrinsic(memcpy, memset)

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

typedef struct {
	unsigned char count;
	char pad[3];
	int value;
	char tail[0x10];
} CellStat;

/* SIZE 0x24 */
typedef struct {
	char pad0[0xc];
	int amount;
	char pad10[0x24 - 0x10];
} Offer;

extern Rec24_99f5a0 gm_DisasterState;
extern CRIME_GRID_CELL gm_CrimeGrid[9][8];
extern GRAPH_SAMPLE gm_CityHistorySamples[16];
extern char tp_ch_PathGrid[];
extern CellStat g_99ef84[8][8];

char d3sm_3D2SuperMap(char*, int, int*, int*, int*);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, ...);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
int gm_CalculateGebaeudeValue(void* e, int k);
unsigned short gm_RandomMod(int n);
void d3_GridPointToWorld(char*, int, int, int);

/* ADDRESS: GOLDDETL 0x004e6470 */
/* ADDRESS: GOLDDE 0x004f82a0 */
void gm_ResetCityStats(void)
{
	memset(&gm_DisasterState, 0, 36);
	memset(gm_RoundTaxStatHistory, 0, 340);
	memset(gm_SimCityStatsRecord, 0, 104);
	memset(((char*) gm_CrimeGrid), 0, 1536);
	memset(((char*) gm_CityHistorySamples), 0, 320);
	memset(gm_CityStatsBuffer, 0, 40);
	gm_DisasterState.head = -1;
	(*(int*) &gm_CityPopulation) = 0;
}

/* ADDRESS: GOLDDETL 0x004e64d0 */
/* ADDRESS: GOLDDE 0x004f8300 */
int gm_PosToStatsGrid(int position, int* column, int* row)
{
	char* g;
	int div;
	int tmp;

	g = (*(char**) tp_ch_PathGrid);
	div = *(int*) (g + 0x20) / 8;
	if (d3sm_3D2SuperMap(g, position, column, row, &tmp) != 0) {
		*column /= div;
		*row /= div;
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004fa750 */
/* ADDRESS: GOLDDETL 0x004e6530 */
/* ADDRESS: GOLDDE 0x004f8360 */
void gm_UpdateBuildingGridStats(void)
{
	float values[64];
	BUILDING_RECORD* e;
	int x;
	int y;
	int i;
	int j;
	int t;
	int index;
	CellStat* row;
	CellStat* q;
	row = g_99ef84[0];
	memset(values, 0, sizeof(values));
	do {
		q = row;
		j = 8;
		do {
			q->count = 0;
			q++;
		} while (--j);
		row = q;
	} while ((int) row < (int) g_99ef84 + 0x600);
	e = gm_StartFilteredEntitySearch(1, 6);
	while (e != 0) {
		if (e->scene_object.p != 0 && gm_PosToStatsGrid((int) (e->scene_object.p + 0x4c), &x, &y) != 0) {
			index = x * 8 + y;
			t = gm_CalculateGebaeudeValue(e, e->condition_percent.s8);
			((CellStat*) g_99ef84)[index].count++;
			values[index] = t;
		}
		e = gm_FindNextFilteredEntity();
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			if (g_99ef84[i][j].count != 0) {
				g_99ef84[i][j].value = (values[i * 8 + j] / g_99ef84[i][j].count);
			}
			else {
				g_99ef84[i][j].value = 0;
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x004e6630 */
/* ADDRESS: GOLDDE 0x004f8460 */
void gm_AddNeighborhoodLawEffect(int key, unsigned char kind, int* ox, int* oy)
{
	int x;
	BUILDING_RECORD* p;
	Offer offer;
	int y;
	int xmax;
	int ymax;
	int i;
	int j;

	gm_GetLawEntry(kind, &offer);
	gm_ResolveEntityById((void**) (&p), 0, 0, key);
	x = gm_RandomMod(8);
	y = gm_RandomMod(8);
	if (p != 0 && p->scene_object.p != 0) {
		gm_PosToStatsGrid((int) (p->scene_object.p + 0x4c), &x, &y);
		gm_CrimeGrid[x][y].supply += offer.amount;
		if (x + 1 > 8) {
			xmax = 8;
		}
		else {
			xmax = x + 1;
		}
		ymax = y + 1;
		if (ymax > 8) {
			ymax = 8;
		}
		for (i = x - 1 < 0 ? 0 : x - 1; i <= xmax; i++) {
			for (j = y - 1 < 0 ? 0 : y - 1; j <= ymax; j++) {
				gm_CrimeGrid[i][j].demand += offer.amount;
			}
		}
		*ox = x;
		*oy = y;
	}
}

/* ADDRESS: GOLD 0x004f8590 */
/* ADDRESS: GOLDTL 0x004fa980 */
/* ADDRESS: GOLDDETL 0x004e6760 */
/* ADDRESS: GOLDDE 0x004f8590 */
void cm_SubtractCrimeGrid(int key, unsigned char kind)
{
	int x;
	BUILDING_RECORD* entity;
	Offer offer;
	int y;
	int xmax;
	int ymax;
	int i;
	int j;

	gm_GetLawEntry(kind, &offer);
	gm_ResolveEntityById((void**) (&entity), 0, 0, key);
	x = gm_RandomMod(8);
	y = gm_RandomMod(8);
	if (entity != 0 && entity->scene_object.p != 0) {
		gm_PosToStatsGrid((int) (entity->scene_object.p + 0x4c), &x, &y);
		gm_CrimeGrid[x][y].supply -= offer.amount;
		if (x + 1 > 8) {
			xmax = 8;
		}
		else {
			xmax = x + 1;
		}
		ymax = y + 1;
		if (ymax > 8) {
			ymax = 8;
		}
		for (i = x - 1 < 0 ? 0 : x - 1; i <= xmax; i++) {
			for (j = y - 1 < 0 ? 0 : y - 1; j <= ymax; j++) {
				gm_CrimeGrid[i][j].demand -= offer.amount;
			}
		}
	}
}

/* ADDRESS: GOLD 0x004f86a0 */
/* ADDRESS: GOLDTL 0x004faa90 */
/* ADDRESS: GOLDDETL 0x004e6870 */
/* ADDRESS: GOLDDE 0x004f86a0 */
void cm_CrimeGridCellToWorld(int x, int y, int c)
{
	char* g;
	int d;
	int a;
	int b;

	g = *(char**) tp_ch_PathGrid;
	d = *(int*) (g + 0x20) / 8;
	a = gm_RandomMod(d) + d * x;
	b = gm_RandomMod(d) + d * y;
	d3_GridPointToWorld(g, a, b, c);
}

/* ADDRESS: GOLDDETL 0x004e68d0 */
/* ADDRESS: GOLDDE 0x004f8700 */
int gm_SelectRandomEntityCandidate(ENTITY_SLOT* o)
{
	int types[20];
	int cand[16];
	BUILDING_RECORD* e;
	int k;
	int tries;
	int t;
	int n;

	types[0] = 1;
	types[1] = 2;
	types[2] = 5;
	types[3] = 7;
	types[4] = 10;
	types[5] = 6;
	types[6] = 4;
	types[7] = 19;
	types[8] = 22;
	types[9] = 9;
	types[10] = 15;
	types[11] = 23;
	types[12] = 25;
	types[13] = 26;
	types[14] = 24;
	types[15] = 8;
	types[16] = 14;
	types[17] = 18;
	types[18] = 20;
	types[19] = 21;
	if (o == 0) {
		return -1;
	}
	n = 0;
	tries = 32;
	e = (BUILDING_RECORD*) o->home_building.p;
	if (e != 0 && e->scene_object.s32 != 0) {
		cand[n++] = e->entity_id.s32;
	}
	e = (BUILDING_RECORD*) o->current_building.p;
	if (e != 0 && e->scene_object.s32 != 0) {
		cand[n++] = e->entity_id.s32;
	}
	while (n < 16 && tries != 0) {
		tries--;
		t = types[gm_RandomMod(4) * 5 + gm_RandomMod(5)];
		k = 0;
		for (e = gm_StartFilteredEntitySearch(1, 5, t); e != 0 && k < 3; e = gm_FindNextFilteredEntity()) {
			if (n >= 16) {
				break;
			}
			if (gm_RandomMod(4) < 3) {
				cand[n++] = e->entity_id.s32;
				k++;
			}
		}
	}
	return cand[gm_RandomMod(n)];
}
