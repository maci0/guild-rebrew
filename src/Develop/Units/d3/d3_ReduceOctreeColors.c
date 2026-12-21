/* clang-format off */
#include "octree.h"
/* clang-format on */

extern COLOR_OCTREE_NODE* d3_OctreeLevels[6];
extern OctRef* d3_OctreeHeap;
extern unsigned int d3_OctreeHeapSize;

void d3_SiftDownOctreeHeap();

/* ADDRESS: GOLDTL 0x0041c290 */
/* ADDRESS: GOLDDETL 0x00419f30 */
/* ADDRESS: GOLDDE 0x00420c90 */
void d3_ReduceOctreeColors(unsigned int limit)
{
	unsigned char lvl;
	unsigned char lvl1;
	unsigned int idx;
	unsigned int i8;

	if (d3_OctreeHeapSize <= limit) {
		return;
	}
	do {
		lvl = d3_OctreeHeap[1].lvl;
		lvl1 = (lvl - 1);
		idx = d3_OctreeHeap[1].idx;
		i8 = idx >> 3;
		if (d3_OctreeLevels[lvl1][i8].count != 0) {
			d3_OctreeHeap[1] = d3_OctreeHeap[d3_OctreeHeapSize];
			d3_OctreeHeapSize--;
		}
		else {
			d3_OctreeHeap[1].lvl = lvl1;
			d3_OctreeHeap[1].idx = (idx >> 3);
		}
		d3_OctreeLevels[lvl1][i8].count += d3_OctreeLevels[lvl][idx].count;
		d3_OctreeLevels[lvl1][i8].r += d3_OctreeLevels[lvl][idx].r;
		d3_OctreeLevels[lvl1][i8].g += d3_OctreeLevels[lvl][idx].g;
		d3_OctreeLevels[lvl1][i8].b += d3_OctreeLevels[lvl][idx].b;
		d3_OctreeLevels[lvl1][i8].mask &= ~(1 << (idx & 7));
		d3_SiftDownOctreeHeap(1);
	} while (d3_OctreeHeapSize > limit);
}
