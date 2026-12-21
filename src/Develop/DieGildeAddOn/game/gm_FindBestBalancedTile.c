/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdlib.h>
/* clang-format on */

/* ADDRESS: GOLDTL 0x004d31d0 */
/* ADDRESS: GOLD 0x004d2170 */
/* ADDRESS: GOLDDETL 0x004c04c0 */
/* ADDRESS: GOLDDE 0x004d2170 */
int gm_FindBestBalancedTile(
	char* self,
	int centerColumn,
	int centerRow,
	int searchRadius,
	unsigned int* resultColumn,
	unsigned int* resultRow
)
{
	char* map;
	float best;
	float f;
	int i;
	int k = 0;
	int r;
	int c;
	int n;
	int d;
	int lo;
	int hi;
	int row_hi;

	map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	i = 0;
	best = 1e9f;
	if (searchRadius > 0) {
		k = centerRow;
		do {
			row_hi = *(int*) (map + 0x20) - 1 < i + centerRow ? *(int*) (map + 0x20) - 1 : i + centerRow;
			lo = k < 0 ? 0 : k;
			r = lo;
			if (r <= row_hi) {
				n = centerRow - r;
				do {
					d = i - abs(n);
					hi = *(int*) (map + 0x20) - 1 < centerColumn + d ? *(int*) (map + 0x20) - 1 : centerColumn + d;
					lo = centerColumn - d;
					lo = lo < 0 ? 0 : lo;
					for (c = lo; c <= hi; c++) {
						int cell = *(int*) (*(char**) (map + 0x24) + (*(int*) (map + 0x20) * r + c) * 0x1c);
						if (cell != 0 && cell != 0xd) {
							f = gm_ScorePositionBalance(
								self,
								c,
								r,
								(float) searchRadius * *(float*) (map + 0x10) * 2.0f
							);
							if (f < best) {
								best = f;
								*resultColumn = c;
								*resultRow = r;
							}
						}
					}
					r++;
					n--;
				} while (r <= row_hi);
			}
			i++;
			k--;
		} while (i < searchRadius);
	}
	if (best != 1e9f) {
		return 1;
	}
	return 0;
}
