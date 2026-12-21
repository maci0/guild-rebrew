#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdlib.h>

/* ADDRESS: GOLD 0x004ce040 */
/* ADDRESS: GOLDTL 0x004cec00 */
/* ADDRESS: GOLDDETL 0x004bc3a0 */
/* ADDRESS: GOLDDE 0x004ce040 */
int gm_FindNearestWalkableTile(int origin_x, int origin_y, int* out_x, int* out_y)
{
	int radius;
	char* scene_map;
	int first_row;
	int grid_size;
	int row_end;
	int candidate_row;
	int column_half_span;
	int column_end;
	int candidate_column;

	scene_map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	radius = 0;
	first_row = origin_y;
	grid_size = *(int*) (scene_map + 0x20);
	for (; radius < 0x40; radius++, first_row--) {
		row_end = (grid_size - 1 < origin_y + radius) ? grid_size - 1 : origin_y + radius;
		for (candidate_row = (first_row < 0) ? 0 : first_row; candidate_row <= row_end; candidate_row++) {
			column_half_span = radius - abs(origin_y - candidate_row);
			column_end = (grid_size - 1 < origin_x + column_half_span) ? grid_size - 1 : origin_x + column_half_span;
			for (candidate_column = (origin_x - column_half_span < 0) ? 0 : origin_x - column_half_span;
				 candidate_column <= column_end;
				 candidate_column++) {
				if (gm_IsMapTileWalkable(candidate_column, candidate_row)) {
					*out_x = candidate_column;
					*out_y = candidate_row;
					return 1;
				}
			}
		}
	}
	return 0;
}
