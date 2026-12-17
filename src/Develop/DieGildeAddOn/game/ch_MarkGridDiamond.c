#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdlib.h>

/* SIZE 0x1c */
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
extern int ch_DirtyGridMinX;
extern int ch_DirtyGridMinY;
extern int ch_DirtyGridMaxX;
extern int ch_DirtyGridMaxY;

#if defined(REBREW_GOLD)
/* Gold404fd2..404fe3 select a 992-byte scene record, TL uses988. */
#define GRID_CONTEXT_POINTER_STRIDE 248
#define ch_DirtyGridMinX (*(int*) 0x5f12a8)
#define ch_DirtyGridMinY (*(int*) 0x5f12ac)
#define ch_DirtyGridMaxX (*(int*) 0x63107c)
#define ch_DirtyGridMaxY (*(int*) 0x631080)
#else
#define GRID_CONTEXT_POINTER_STRIDE 247
#endif

/* ADDRESS: GOLDTL 0x00405a50 */
/* ADDRESS: GOLDDETL 0x00404cf0 */
int ch_MarkGridDiamond(int center_x, int center_y, int scene_index, int cell_type, int radius)
{
	Grid* grid_view;
	int radius_offset = 0;
	int row;
	int row_end;
	int column;
	int column_end;
	int row_distance;
	int column_half_span;

	grid_view = ((Grid**) tp_ch_PathGrid)[(scene_index & 0xff) * GRID_CONTEXT_POINTER_STRIDE];
	if (((Grid**) tp_ch_PathGrid)[0] != grid_view && *(Grid**) (d3_ActiveScene + 0xb0) != grid_view) {
		return 0;
	}
	if (grid_view == 0) {
		return 0;
	}
	for (; radius_offset < grid_view->side_length; radius_offset++) {
		if (radius_offset >= radius) {
			break;
		}
		row_end = grid_view->side_length - 2 < center_y + radius_offset ? grid_view->side_length - 2
																		: center_y + radius_offset;
		row = center_y - radius_offset < 1 ? 1 : center_y - radius_offset;
		for (; row <= row_end; row++) {
			row_distance = abs(center_y - row);
			column_half_span = radius_offset - row_distance;
			column_end = grid_view->side_length - 2 < center_x + column_half_span ? grid_view->side_length - 2
																				  : center_x + column_half_span;
			column = center_x - column_half_span;
			if (column < 1) {
				column = 1;
			}
			for (; column <= column_end; column++) {
				if (row >= 1 && row < grid_view->side_length - 1 && column >= 1 &&
					column < grid_view->side_length - 1) {
					grid_view->cells[grid_view->side_length * row + column].cell_type = cell_type;
				}
			}
		}
	}
	if (center_x - radius < ch_DirtyGridMinX) {
		ch_DirtyGridMinX = center_x - radius;
	}
	if (center_x + radius > ch_DirtyGridMaxX) {
		ch_DirtyGridMaxX = center_x + radius + 1;
	}
	if (center_y - radius < ch_DirtyGridMinY) {
		ch_DirtyGridMinY = center_y - radius;
	}
	if (center_y + radius > ch_DirtyGridMaxY) {
		ch_DirtyGridMaxY = center_y + radius + 1;
	}
	return 1;
}
