/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
unsigned short gm_RandomMod(int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_action.h"
/* clang-format on */
void d3_GridPointToWorld(char*, int, int, int);

/* Places a marker on a free cell near a position of the current room map. */
/* ADDRESS: GOLD 0x00405160 */
/* ADDRESS: GOLDTL 0x00405c70 */
/* ADDRESS: GOLDDETL 0x00404ea0 */
/* ADDRESS: GOLDDE 0x00405160 */
int ch_SelectNearbyPosition(float* pos, int marker)
{
	char* map;
	int col;
	int row;
	float height;
	int x;
	int y;

	map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	if (map == 0) {
		return 0;
	}
	d3sm_3D2SuperMap(map, pos, &col, &row, &height);
	x = gm_RandomMod(10) + col - 4;
	y = gm_RandomMod(10) + row - 4;
	if (*(int*) (map + 0x20) - 2 < x) {
		x = *(int*) (map + 0x20) - 2;
	}
	if (x < 2) {
		x = 2;
	}
	if (*(int*) (map + 0x20) - 2 < y) {
		y = *(int*) (map + 0x20) - 2;
	}
	if (y < 2) {
		y = 2;
	}
	if (ch_FindWalkableCell(map, pos, pos, x, y, &x, &y, 600, 0)) {
		d3_GridPointToWorld(map, x, y, marker);
	}
	else {
		d3_GridPointToWorld(map, col, row, marker);
	}
	return 1;
}
