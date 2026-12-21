char d3_GridPointToWorld(int, int, int, float*);
#include "Develop/DieGildeAddOn/game/ch_action.h"

/* ADDRESS: GOLDDETL 0x00407470 */
/* ADDRESS: GOLDDE 0x00407740 */
int ch_ConvertGridPointToCharacterGrid(
	int grid_x,
	int grid_y,
	int grid_z,
	int grid_context,
	int out_grid_x,
	int out_grid_y
)
{
	float vector[4];

	if (d3_GridPointToWorld(grid_x, grid_y, grid_z, vector)) {
		ch_WorldToGridCoordinates((float*) grid_context, vector, (int*) out_grid_x, (int*) out_grid_y);
		return 1;
	}
	return 0;
}
