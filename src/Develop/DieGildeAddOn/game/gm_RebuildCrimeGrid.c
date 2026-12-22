#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "game_data.h"

#include <string.h>
BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
int gm_PosToStatsGrid(char* a1, int* a2, int* a3);
int gm_GetLawEntry(int idx, void* dst);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/client_types.h"
extern CRIME_GRID_CELL gm_CrimeGrid[9][8];
extern int d2_ActiveCannonUiState[8];
extern char cm_CrimeRecords[];
#if defined(REBREW_GOLD)
#define CRIME_GRID_START ((int) gm_CrimeGrid + 0xc)
#define CRIME_REC_END ((int) d2_ActiveCannonUiState)
#elif defined(REBREW_GOLDDETL)
#define CRIME_GRID_START ((int) gm_CrimeGrid + 0xc)
#define CRIME_REC_END ((int) d2_ActiveCannonUiState)
#else
#define CRIME_GRID_START ((int) gm_CrimeGrid + 0xc)
#define CRIME_REC_END ((int) d2_ActiveCannonUiState)
#endif
typedef struct {
	float half;
	float full;
	int count;
	char pad[0xc];
} CrimeCell;
extern CrimeCell g_0091ae6c[8][8];

/* ADDRESS: GOLD 0x004f8920 */
/* ADDRESS: GOLDTL 0x004fad10 */
/* ADDRESS: GOLDDETL 0x004e6af0 */
/* ADDRESS: GOLDDE 0x004f8920 */
void gm_RebuildCrimeGrid(void)
{
	char* rec;
	unsigned char record[0x2d];
	GM_LAW_ENTRY stats;
	BUILDING_RECORD* building;
	CrimeCell* p;
	BUILDING_PROTOTYPE* proto;
	int x;
	int y;
	int xmax;
	int ymax;
	int i;
	int j;
	float full;

	p = (CrimeCell*) CRIME_GRID_START;
	do {
		j = 8;
		do {
			*(int*) &p->full = 0;
			*(int*) &p->half = 0;
			p->count = 0;
			p++;
		} while (--j);
	} while ((int) p < (int) (CRIME_GRID_START + 0x600));
	rec = cm_CrimeRecords;
	do {
		if (*(int*) (rec + 0x25) != 0 && *(int*) rec != -1) {
			memcpy(record, rec, 0x2d);
			building = gm_StartFilteredEntitySearch(1, 1, *(int*) (record + 0x21));
			if (building != 0 && building->type.u8 != 0) {
				proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[building->type.u8];
				if (building->scene_object.p != 0 && (proto->category < 0xb || proto->category > 0xd) &&
					proto->category != 0x10 && gm_PosToStatsGrid(building->scene_object.p + 0x4c, &x, &y) != 0) {
					gm_GetLawEntry(record[0x1c], &stats);
					full = (float) *(short*) (record + 0x1a) / stats.initial_count * stats.severity;
					g_0091ae6c[x][y].half += full * 0.5f;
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
							p = &g_0091ae6c[i][j];
							p->full += full;
							p->half += full * 0.5f;
						}
					}
				}
			}
		}
		rec += 0x2d;
	} while ((int) rec < (int) CRIME_REC_END);
}
