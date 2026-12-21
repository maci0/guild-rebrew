extern void* ch_PathGridMap;

#include "Develop/DieGildeAddOn/game/ch_action.h"

#if defined(REBREW_GOLD)
extern void* ch_GoldPathGridMap;
#define ch_PathGridMap ch_GoldPathGridMap
#endif

/* ADDRESS: GOLDTL 0x00408320 */
/* ADDRESS: GOLDDETL 0x004074c0 */
/* ADDRESS: GOLD 0x00407790 */
/* ADDRESS: GOLDDE 0x00407790 */
int ch_CollectCharacterOccupiedCells(int scene_supermap, char* character, int* cell_write_cursor)
{
	int* cell_y_cursor;
	int* first_cell;
	int* linked_object_slot;
	char* movement_task;
	unsigned char* path_point;
	int path_point_index;
	int path_point_end_index;
	int cell_flags;
	int character_grid_x;
	int character_grid_y;

	first_cell = cell_write_cursor;
	linked_object_slot = *(int**) (character + 0x124);
	movement_task = *(char**) (character + 0x128);
	if (linked_object_slot != 0) {
		ch_WorldToGridCoordinates(
			(float*) ch_PathGridMap,
			(float*) ((char*) (*linked_object_slot) + 0x4c),
			cell_write_cursor,
			cell_write_cursor + 1
		);
		cell_write_cursor[2] = 8;
		cell_write_cursor += 3;
	}
	ch_WorldToGridCoordinates(
		(float*) ch_PathGridMap,
		(float*) (*(char**) (character + 0x34) + 0x4c),
		&character_grid_x,
		&character_grid_y
	);
	cell_write_cursor[0] = character_grid_x;
	cell_write_cursor[1] = character_grid_y;
	cell_write_cursor[2] = 1;
	cell_write_cursor += 3;
	if (movement_task != 0 && movement_task[9] == '-' && *(int*) (movement_task + 0xf4) != 0 &&
		*(int*) (movement_task + 0x154) == -1) {
		path_point_index = *(int*) (movement_task + 0xf8);
		if (*(int**) (character + 0x124) != 0) {
			path_point_end_index = 2;
		}
		else {
			path_point_end_index = 1;
		}
		path_point_end_index = path_point_index + path_point_end_index;
		while (path_point_index < path_point_end_index && path_point_index < *(int*) (movement_task + 0xf0)) {
			path_point = (unsigned char*) (*(int*) (movement_task + 0xf4) + path_point_index * 2);
			ch_ConvertGridPointToCharacterGrid(
				scene_supermap,
				path_point[0],
				path_point[1],
				(int) ch_PathGridMap,
				(int) cell_write_cursor,
				(int) (cell_write_cursor + 1)
			);
			cell_write_cursor[2] = 2;
			cell_write_cursor += 3;
			path_point_index++;
		}
	}
	cell_write_cursor[2] = 0;
	if (first_cell[2] != 0) {
		cell_y_cursor = first_cell + 1;
		do {
			cell_flags = cell_y_cursor[1];
			if (cell_flags & 4) {
				break;
			}
			if (cell_y_cursor[4] == 0) {
				break;
			}
			if (cell_y_cursor[4] & 4) {
				break;
			}
			if (cell_y_cursor[2] > cell_y_cursor[-1] && cell_y_cursor[3] < cell_y_cursor[0]) {
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1] + 1;
				cell_write_cursor[1] = cell_y_cursor[0];
				cell_write_cursor += 3;
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1];
				cell_write_cursor[1] = cell_y_cursor[0] - 1;
				cell_write_cursor += 3;
			}
			else if (cell_y_cursor[2] > cell_y_cursor[-1] && cell_y_cursor[3] > cell_y_cursor[0]) {
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1] + 1;
				cell_write_cursor[1] = cell_y_cursor[0];
				cell_write_cursor += 3;
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1];
				cell_write_cursor[1] = cell_y_cursor[0] + 1;
				cell_write_cursor += 3;
			}
			else if (cell_y_cursor[2] < cell_y_cursor[-1] && cell_y_cursor[3] > cell_y_cursor[0]) {
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1] - 1;
				cell_write_cursor[1] = cell_y_cursor[0];
				cell_write_cursor += 3;
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1];
				cell_write_cursor[1] = cell_y_cursor[0] + 1;
				cell_write_cursor += 3;
			}
			else if (cell_y_cursor[2] < cell_y_cursor[-1] && cell_y_cursor[3] < cell_y_cursor[0]) {
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1] - 1;
				cell_write_cursor[1] = cell_y_cursor[0];
				cell_write_cursor += 3;
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1];
				cell_write_cursor[1] = cell_y_cursor[0] - 1;
				cell_write_cursor += 3;
			}
			cell_y_cursor += 3;
		} while (cell_y_cursor[1] != 0);
	}
	cell_write_cursor[2] = 0;
	return 1;
}
