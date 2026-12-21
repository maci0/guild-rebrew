#include "octree.h"

extern COLOR_OCTREE_NODE* d3_OctreeLevels[6];
extern int d3_OctreePaletteCount;
void* calloc(int n, int size);

/* ADDRESS: GOLDDETL 0x00419b10 */
/* ADDRESS: GOLDDE 0x00420870 */
int d3_AllocOctreeNodes(void)
{
	COLOR_OCTREE_NODE** p;

	d3_OctreeLevels[0] = calloc(0x18, 1);
	d3_OctreeLevels[1] = calloc(0x18, 8);
	d3_OctreeLevels[2] = calloc(0x18, 0x40);
	d3_OctreeLevels[3] = calloc(0x18, 0x200);
	d3_OctreeLevels[4] = calloc(0x18, 0x1000);
	d3_OctreeLevels[5] = calloc(0x18, 0x8000);
	for (p = d3_OctreeLevels; (int) p <= (int) &d3_OctreeLevels[5]; p++) {
		if (*p == 0) {
			return 0;
		}
	}
	d3_OctreePaletteCount = 0;
	return 1;
}
