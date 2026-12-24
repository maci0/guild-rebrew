#include <math.h>
#include <stdlib.h>

/*
 * Nearest walkable cell search over the square map grid.
 *
 * map+0x20 is the grid size (row and column count), map+0x24 points at the
 * cell records. A record is 0x1c bytes and its first dword holds the cell
 * type; type 0 and 0x0d are not walkable.
 *
 * flags & 0x10 takes the world position of (x, y) from "to" instead of
 * converting it. flags & 1 asks for the nearest cell by world distance; without
 * either flag the first walkable cell found in the diamond around (x, y) wins.
 * The diamond is rescanned for every radius, rows from max(1, y - radius) to
 * min(size - 1, y + radius), so row 0 is never used as a start row.
 *
 * Returns 1 when a cell was stored through outX/outY.
 */

char d3_GridPointToWorld(char*, int, int, float*);

/* ADDRESS: GOLDTL 0x00407e30 */
/* ADDRESS: GOLDDETL 0x00406fd0 */
/* ADDRESS: GOLDDE 0x004072a0 */
char ch_FindWalkableCell(
	char* supermap,
	float* source_position,
	float* target_position,
	int center_x,
	int center_y,
	int* out_grid_x,
	int* out_grid_y,
	int max_radius,
	int search_flags
)
{
	int radius = 0;
	float best_distance = 1e11f;
	float pts[12];
#define source_world_point (pts)
#define target_world_point (pts + 4)
#define candidate_world_point (pts + 8)
	int row;
	int col;
	int column_end;
	int column_half_span;
	int cell_type;
	int use_target_world_point;
	float candidate_distance;
	float delta_x;
	float delta_y;
	float delta_z;

	if (supermap == 0 || *(int**) (supermap + 0x24) == 0 || out_grid_x == 0 || out_grid_y == 0) {
		return 0;
	}

	use_target_world_point = search_flags & 0x10;
	if (use_target_world_point) {
		cell_type = (*(int**) (supermap + 0x24))[(*(int*) (supermap + 0x20) * center_y + center_x) * 7];
		if (cell_type != 0 && cell_type != 0x0d) {
			*out_grid_x = center_x;
			*out_grid_y = center_y;
			return 1;
		}
		target_world_point[0] = target_position[0];
		target_world_point[1] = target_position[1];
		target_world_point[2] = target_position[2];
		source_world_point[0] = source_position[0];
		source_world_point[1] = source_position[1];
		source_world_point[2] = source_position[2];
	}
	else {
		d3_GridPointToWorld(supermap, center_x, center_y, target_world_point);
		source_world_point[0] = source_position[0];
		source_world_point[1] = source_position[1];
		source_world_point[2] = source_position[2];
	}
	*out_grid_x = -1;
	*out_grid_y = -1;

	if ((search_flags & 1) || use_target_world_point) {
		int row_end;

		for (; radius < *(int*) (supermap + 0x20) && radius < max_radius; radius++) {
			row_end =
				(*(int*) (supermap + 0x20) - 1 < center_y + radius) ? *(int*) (supermap + 0x20) - 1 : center_y + radius;
			for (row = (center_y - radius < 1) ? 1 : center_y - radius; row <= row_end; row++) {
				column_half_span = radius - abs(center_y - row);
				column_end = (*(int*) (supermap + 0x20) - 1 < center_x + column_half_span)
								 ? *(int*) (supermap + 0x20) - 1
								 : center_x + column_half_span;
				for (col = (center_x - column_half_span < 0) ? 0 : center_x - column_half_span; col <= column_end;
					 col++) {
					if (row >= 0 && row < *(int*) (supermap + 0x20) && col >= 0 && col < *(int*) (supermap + 0x20)) {
						cell_type = (*(int**) (supermap + 0x24))[(*(int*) (supermap + 0x20) * row + col) * 7];
						if (cell_type != 0 && cell_type != 0x0d) {
							if (d3_GridPointToWorld(supermap, col, row, candidate_world_point)) {
								delta_x = source_world_point[0] - candidate_world_point[0];
								delta_y = source_world_point[1] - candidate_world_point[1];
								delta_z = source_world_point[2] - candidate_world_point[2];
								candidate_distance = sqrt(delta_z * delta_z + delta_y * delta_y + delta_x * delta_x);
								delta_x = target_world_point[0] - candidate_world_point[0];
								delta_y = target_world_point[1] - candidate_world_point[1];
								delta_z = target_world_point[2] - candidate_world_point[2];
								candidate_distance +=
									(float) sqrt(delta_z * delta_z + delta_y * delta_y + delta_x * delta_x);
								if (candidate_distance < best_distance) {
									*out_grid_x = col;
									*out_grid_y = row;
									best_distance = candidate_distance;
								}
							}
						}
					}
				}
			}
		}
	}
	else {
		int row_end;

		for (; radius < *(int*) (supermap + 0x20) && radius < max_radius; radius++) {
			row_end =
				(*(int*) (supermap + 0x20) - 1 < center_y + radius) ? *(int*) (supermap + 0x20) - 1 : center_y + radius;
			for (row = (center_y - radius < 1) ? 1 : center_y - radius; row <= row_end; row++) {
				column_half_span = radius - abs(center_y - row);
				column_end = (*(int*) (supermap + 0x20) - 1 < center_x + column_half_span)
								 ? *(int*) (supermap + 0x20) - 1
								 : center_x + column_half_span;
				for (col = (center_x - column_half_span < 0) ? 0 : center_x - column_half_span; col <= column_end;
					 col++) {
					if (row >= 0 && row < *(int*) (supermap + 0x20) && col >= 0 && col < *(int*) (supermap + 0x20)) {
						cell_type = (*(int**) (supermap + 0x24))[(*(int*) (supermap + 0x20) * row + col) * 7];
						if (cell_type != 0 && cell_type != 0x0d) {
							*out_grid_x = col;
							*out_grid_y = row;
							return 1;
						}
					}
				}
			}
		}
	}
	if (*out_grid_x != -1 || *out_grid_y != -1) {
		return 1;
	}
	*out_grid_x = center_x;
	*out_grid_y = center_y;
	return 0;
}
