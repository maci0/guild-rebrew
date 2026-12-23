/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>
#include <stdlib.h>
/* clang-format on */

void d3_TransformPoint(char*, char*, float*);
char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
void d3_GridPointToWorld(char*, int, int, float*);

/* ADDRESS: GOLDDETL 0x004bc340 */
/* ADDRESS: GOLDDE 0x004cdfe0 */
int gm_IsMapTileWalkable(int x, int y)
{
	char* m;
	int n;
	int v;

	m = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	n = *(int*) (m + 0x20);
	if (x > n || x < 0 || y < 0 || y > n) {
		return 0;
	}
	if (x >= n || y >= n) {
		return 0;
	}
	v = *(int*) (*(char**) (m + 0x24) + (y * n + x) * 28);
	if (v == 0 || v == 0xd) {
		return 0;
	}
	return 1;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004cecf0 */
unsigned int d3_FindGridCellOutsideRadius(char* originNode, int* outColumn, int* outRow, int selectFarthest)
{
	int found;
	char* m;
	float start[4];
	float hit[4];
	float d;
	float best1;
	float best2;
	int col;
	int row;
	float height;
	int x1;
	int y1;
	int x2;
	int y2;
	int i;
	int x;
	int y;
	int maxx;
	int maxy;
	int minx;
	int miny;
	int span;

	best1 = 1e8f;
	m = *(char**) ((char*) d3_ActiveScene + 0xb0);
	best2 = 0.0f;
	x1 = 0;
	y1 = 0;
	x2 = 0;
	y2 = 0;
	found = 0;
	i = 0;
	d3_TransformPoint(originNode, originNode + 0x4c, start);
	if (!d3sm_3D2SuperMap(m, start, &col, &row, &height)) {
		return 0;
	}
	do {
		maxy = __min(*(int*) (m + 0x20) - 1, row + i);
		miny = __max(0, row - i);
		for (y = miny; y <= maxy; y++) {
			span = i - abs(row - y);
			maxx = __min(*(int*) (m + 0x20) - 1, span + col);
			minx = __max(0, col - span);
			for (x = minx; x <= maxx; x++) {
				if (!gm_IsMapTileWalkable(x, y)) {
					continue;
				}
				d3_GridPointToWorld(m, x, y, hit);
				hit[0] = start[0] - hit[0];
				hit[1] = start[1] - hit[1];
				hit[2] = start[2] - hit[2];
				d = sqrt(hit[2] * hit[2] + hit[1] * hit[1] + hit[0] * hit[0]);
				if (d < best1 && d > 30.0) {
					best1 = d;
					x1 = x;
					y1 = y;
					found = 1;
				}
				if (d > best2 && d > 30.0) {
					best2 = d;
					x2 = x;
					y2 = y;
					found = 1;
				}
			}
		}
		i++;
	} while (i < 0x40);
	if (!found) {
		return 0;
	}
	if (selectFarthest == 0) {
		*outColumn = x1;
		*outRow = y1;
		return 1;
	}
	*outColumn = x2;
	*outRow = y2;
	return 1;
}
#endif
