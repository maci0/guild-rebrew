/* SIZE 0x1c */
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct {
	int cell_type;
	int pad[6];
} Cell;

typedef struct {
	char pad0[0x20];
	int side_length;
	Cell* cells;
} Grid;

extern char tp_ch_PathGrid[];
extern int ch_GridBackupLayerA[];
extern int ch_GridBackupLayerB[];
extern int ch_DirtyGridMinX;
extern int ch_DirtyGridMinY;
extern int ch_DirtyGridMaxX;
extern int ch_DirtyGridMaxY;

/* ADDRESS: GOLDDETL 0x00404c00 */
void ch_RestoreGridRegion(Grid* grid_view)
{
	int* backup_layer;
	int column;
	int row;

	if ((*(Grid**) tp_ch_PathGrid) == grid_view) {
		backup_layer = ch_GridBackupLayerA;
	}
	else if (*(Grid**) (((char*) d3_ActiveScene) + 0xb0) == grid_view) {
		backup_layer = ch_GridBackupLayerB;
	}
	else {
		return;
	}
	ch_DirtyGridMinX = ch_DirtyGridMinX < 0 ? 0 : ch_DirtyGridMinX;
	if (grid_view->side_length < ch_DirtyGridMaxX) {
		ch_DirtyGridMaxX = grid_view->side_length;
	}
	ch_DirtyGridMinY = ch_DirtyGridMinY < 0 ? 0 : ch_DirtyGridMinY;
	if (grid_view->side_length < ch_DirtyGridMaxY) {
		ch_DirtyGridMaxY = grid_view->side_length;
	}
	for (column = ch_DirtyGridMinX; column < ch_DirtyGridMaxX; column++) {
		for (row = ch_DirtyGridMinY; row < ch_DirtyGridMaxY; row++) {
			grid_view->cells[grid_view->side_length * row + column].cell_type =
				backup_layer[grid_view->side_length * row + column];
		}
	}
	ch_DirtyGridMinX = grid_view->side_length;
	ch_DirtyGridMaxX = 0;
	ch_DirtyGridMinY = grid_view->side_length;
	ch_DirtyGridMaxY = 0;
}
