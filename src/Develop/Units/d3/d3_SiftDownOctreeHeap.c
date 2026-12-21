/* clang-format off */
#include "octree.h"
/* clang-format on */

extern COLOR_OCTREE_NODE* d3_OctreeLevels[6];
extern OctRef* d3_OctreeHeap;
extern unsigned int d3_OctreeHeapSize;

/* ADDRESS: GOLDDETL 0x00419e30 */
/* ADDRESS: GOLDDE 0x00420b90 */
void d3_SiftDownOctreeHeap(unsigned int half, int unused)
{
	unsigned char lvl;
	unsigned int idx;
	unsigned int key;
	unsigned int j;
	unsigned int i;

	/* the parameter slot holds the midpoint, as in the reference frame */
	i = half;
	half = d3_OctreeHeapSize >> 1;
	lvl = d3_OctreeHeap[i].lvl;
	idx = d3_OctreeHeap[i].idx;
	key = d3_OctreeLevels[lvl][idx].key;
	while (i <= half) {
		j = i * 2;
		if (j < d3_OctreeHeapSize && d3_OctreeLevels[d3_OctreeHeap[j].lvl][d3_OctreeHeap[j].idx].key >
										 d3_OctreeLevels[d3_OctreeHeap[j + 1].lvl][d3_OctreeHeap[j + 1].idx].key) {
			j++;
		}
		if (key <= d3_OctreeLevels[d3_OctreeHeap[j].lvl][d3_OctreeHeap[j].idx].key) {
			break;
		}
		d3_OctreeHeap[i] = d3_OctreeHeap[j];
		i = j;
	}
	d3_OctreeHeap[i].lvl = lvl;
	d3_OctreeHeap[i].idx = idx;
}
