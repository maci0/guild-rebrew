/* clang-format off */
#include <math.h>
#include <stdlib.h>

#include "Develop/Units/d3/d3sm_map_record.h"
/* clang-format on */
/* ADDRESS: GOLD 0x0045efb0 */
/* ADDRESS: GOLDTL 0x0045b7e0 */
/* ADDRESS: GOLDDETL 0x004508a0 */
/* ADDRESS: GOLDDE 0x0045efc0 */
char d3sm_FindNearestValidCell(int grid, int startCol, int startRow, int* outCol, int* outRow)
{
	int* base;
	int n;
	int i = 0;
	int rowEnd;
	int row;
	int colEnd;
	int col;
	int span;
	int type;

	if (grid == 0) {
		return 0;
	}
	base = ((D3SM_MAP_RECORD*) grid)->f_24.ip;
	if (base == 0) {
		return 0;
	}
	if (outCol == 0) {
		return 0;
	}
	if (outRow == 0) {
		return 0;
	}
	n = ((D3SM_MAP_RECORD*) grid)->f_20;
	for (; i < n; i++) {
		rowEnd = (n - 1 < i + startRow) ? n - 1 : i + startRow;
		row = (startRow - i < 0) ? 0 : startRow - i;
		while (row <= rowEnd) {
			span = i - abs(startRow - row);
			colEnd = (n - 1 < startCol + span) ? n - 1 : startCol + span;
			col = (startCol - span < 0) ? 0 : startCol - span;
			while (col <= colEnd) {
				if (row >= 0 && row < n && col >= 0 && col < n) {
					type = base[(((D3SM_MAP_RECORD*) grid)->f_20 * row + col) * 7];
					if (type != 0 && type != 0x0d) {
						*outCol = col;
						*outRow = row;
						return 1;
					}
				}
				col++;
			}
			row++;
		}
	}
	return 0;
}
