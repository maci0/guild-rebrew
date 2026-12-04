// SIZE 0x1c
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct {
	int v;
	int pad[6];
} Cell;

typedef struct {
	char pad0[0x20];
	int n;
	Cell* cells;
} Grid;

extern char tp_ch_PathGrid[];
extern int ch_GridBackupLayerA[];
extern int ch_GridBackupLayerB[];

/* ADDRESS: GOLDDE 0x00404b90 */
void __cdecl ch_BackupGrid(Grid* grid)
{
	int* dst;
	int i;
	int j;

	if ((*(Grid**)tp_ch_PathGrid) == grid) {
		dst = ch_GridBackupLayerA;
	} else if (*(Grid**) (((char*)d3_ActiveScene) + 0xb0) == grid) {
		dst = ch_GridBackupLayerB;
	} else {
		return;
	}
	for (i = 0; i < grid->n; i++) {
		for (j = 0; j < grid->n; j++) {
			dst[grid->n * j + i] = grid->cells[grid->n * j + i].v;
		}
	}
}
