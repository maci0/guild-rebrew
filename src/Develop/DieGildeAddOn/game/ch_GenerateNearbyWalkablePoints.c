/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned short gm_RandomMod(unsigned short);
char d3sm_3D2SuperMap(char*, float*, int*, int*, int*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_action.h"
/* clang-format on */
void d3_GridPointToWorld(char*, int, int, float*);

/* ADDRESS: GOLDTL 0x004bc8a0 */
/* ADDRESS: GOLDDETL 0x004aa7f0 */
/* ADDRESS: GOLDDE 0x004bc390 */
int ch_GenerateNearbyWalkablePoints(float* position, int count, float* out)
{
	int ny;
	int y;
	int x;
	int z;
	int nx;
	int idx;
	char* grid;

	grid = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	d3sm_3D2SuperMap(grid, position, &x, &y, &z);
	for (idx = 0; idx < count; idx++) {
		nx = gm_RandomMod(10) + x - 4;
		ny = gm_RandomMod(10) + y - 4;
		if (*(int*) (grid + 0x20) - 2 < nx) {
			nx = *(int*) (grid + 0x20) - 2;
		}
		if (nx < 2) {
			nx = 2;
		}
		if (*(int*) (grid + 0x20) - 2 < ny) {
			ny = *(int*) (grid + 0x20) - 2;
		}
		if (ny < 2) {
			ny = 2;
		}
		if (ch_FindWalkableCell(grid, position, position, nx, ny, &nx, &ny, 0x258, 0) != 0) {
			d3_GridPointToWorld(grid, nx, ny, out + idx * 4);
		}
		else {
			d3_GridPointToWorld(grid, x, y, out + idx * 4);
		}
	}
	return count;
}
