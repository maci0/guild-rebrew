/* clang-format off */
#include "octree.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern COLOR_OCTREE_NODE* d3_OctreeLevels[6];

/* ADDRESS: GOLDDETL 0x0041a050 */
/* ADDRESS: GOLDDE 0x00420db0 */
void d3_AssignOctreePalette(int node_idx, int level)
{
	int i;
	unsigned int cnt;
	unsigned int gg;
	unsigned int bb;
	COLOR_OCTREE_NODE* node;

	if (d3_OctreeLevels[level][node_idx].mask != 0) {
		for (i = 7; i >= 0; i--) {
			if (d3_OctreeLevels[level][node_idx].mask & (1 << i)) {
				d3_AssignOctreePalette(node_idx * 8 + i, level + 1);
			}
		}
	}
	node = &d3_OctreeLevels[level][node_idx];
	if (node->count != 0) {
		node->idx = d3_OctreePaletteCount;
		cnt = d3_OctreeLevels[level][node_idx].count;
		gg = d3_OctreeLevels[level][node_idx].g;
		bb = d3_OctreeLevels[level][node_idx].b;
		d3_OctreePalette[0][d3_OctreePaletteCount] = ((d3_OctreeLevels[level][node_idx].r + cnt / 2) / cnt);
		d3_OctreePalette[1][d3_OctreePaletteCount] = ((cnt / 2 + gg) / cnt);
		d3_OctreePalette[2][d3_OctreePaletteCount++] = ((cnt / 2 + bb) / cnt);
	}
}
