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
extern int g_14d1f40[];
extern int g_1511f40[];

/* ADDRESS: GOLDDE 0x00404b90 */
void __cdecl ch_BackupGrid(Grid* grid)
{
	int* dst;
	int i;
	int j;

	if ((*(Grid**)tp_ch_PathGrid) == grid) {
		dst = g_14d1f40;
	} else if (*(Grid**) (((char*)d3_ActiveScene) + 0xb0) == grid) {
		dst = g_1511f40;
	} else {
		return;
	}
	for (i = 0; i < grid->n; i++) {
		for (j = 0; j < grid->n; j++) {
			dst[grid->n * j + i] = grid->cells[grid->n * j + i].v;
		}
	}
}
