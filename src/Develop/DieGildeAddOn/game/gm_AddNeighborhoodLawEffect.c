#include "Develop/DieGildeAddOn/game/spiel.h"

/* SIZE 0x24 */
#include "Develop/DieGildeAddOn/game/building_record.h"
typedef struct {
	char pad0[0xc];
	int amount;
	char pad10[0x24 - 0x10];
} Offer;

/* SIZE 0x18 */
#include "Develop/client_types.h"
typedef CRIME_GRID_CELL Cell;

extern CRIME_GRID_CELL gm_CrimeGrid[9][8];

#include "Develop/DieGildeAddOn/game/game_law.h"

unsigned short gm_RandomMod(int n);
void gm_PosToStatsGrid(char* pos, int* x, int* y);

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
		gm_PosToStatsGrid(p->scene_object.p + 0x4c, &x, &y);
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
