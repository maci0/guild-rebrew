#include "Develop/DieGildeAddOn/game/spiel.h"

/* SIZE 0x24 */
#include "Develop/DieGildeAddOn/game/building_record.h"
typedef struct {
	char pad0[0xc];
	int amount;
	char pad10[0x24 - 0x10];
} Offer;

#include "Develop/client_types.h"

extern CRIME_GRID_CELL gm_CrimeGrid[9][8];

#include "Develop/DieGildeAddOn/game/game_law.h"

unsigned short gm_RandomMod(int n);
void gm_PosToStatsGrid(char* pos, int* x, int* y);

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
		gm_PosToStatsGrid(entity->scene_object.p + 0x4c, &x, &y);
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
