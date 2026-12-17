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

/* ADDRESS: GOLDDETL 0x00404b90 */
void ch_BackupGrid(Grid* grid_view)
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
	for (column = 0; column < grid_view->side_length; column++) {
		for (row = 0; row < grid_view->side_length; row++) {
			backup_layer[grid_view->side_length * row + column] =
				grid_view->cells[grid_view->side_length * row + column].cell_type;
		}
	}
}
