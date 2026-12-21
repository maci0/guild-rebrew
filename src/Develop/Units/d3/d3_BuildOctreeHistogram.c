/* clang-format off */
#include "octree.h"
/* clang-format on */

extern COLOR_OCTREE_NODE* d3_OctreeLevels[6];
extern OctRef* d3_OctreeHeap;
extern unsigned int d3_OctreeHeapSize;
extern unsigned short d3_OctreeMortonB[256];
extern unsigned short d3_OctreeMortonG[256];
extern unsigned short d3_OctreeMortonR[256];
void* malloc(unsigned int size);
void d3_SiftDownOctreeHeap(unsigned int idx);

/* ADDRESS: GOLDTL 0x0041bf90 */
/* ADDRESS: GOLDDETL 0x00419c30 */
/* ADDRESS: GOLDDE 0x00420990 */
int d3_BuildOctreeHistogram(unsigned char* pixels, unsigned int count)
{
	unsigned int left;
	unsigned int key;
	unsigned int c;
	unsigned int i;
	unsigned int idx;
	unsigned int bit;
	unsigned int byte_offset;
	COLOR_OCTREE_NODE** pp;

	d3_OctreeHeap = malloc(0x20004);
	if (!d3_OctreeHeap) {
		return 0;
	}
	for (left = count; left > 0; left--) {
		key = d3_OctreeMortonB[pixels[2]] + d3_OctreeMortonG[pixels[1]] + d3_OctreeMortonR[pixels[0]];
		d3_OctreeLevels[5][key].count++;
		pixels += 3;
	}
	d3_OctreeHeapSize = 0;
	for (i = 0; i < 0x8000; i++) {
		c = d3_OctreeLevels[5][i].count;
		if (c) {
			d3_OctreeHeapSize++;
			d3_OctreeHeap[d3_OctreeHeapSize].lvl = 5;
			d3_OctreeHeap[d3_OctreeHeapSize].idx = i;
			d3_OctreeLevels[5][i].key = c;
			d3_OctreeLevels[5][i].r =
				((((((i >> 2) & 0x1000 | i & 0x800) >> 2 | i & 0x100) >> 2 | i & 0x20) >> 1 | (i & 4) * 2) + 4) * c;
			d3_OctreeLevels[5][i].g =
				(((((i >> 2) & 0x800 | i & 0x400) >> 2 | i & 0x80) >> 2 | (i & 2) << 2 | i & 0x10) + 4) * c;
			d3_OctreeLevels[5][i].b =
				(((((i >> 2) & 0x400 | i & 0x200) >> 2 | i & 0x40) >> 1 | ((i & 1) << 2 | i & 8) * 2) + 4) * c;
			idx = i;
			for (pp = d3_OctreeLevels + 4; (int) pp >= (int) d3_OctreeLevels; pp--) {
				bit = idx & 7;
				idx >>= 3;
				byte_offset = idx * sizeof(COLOR_OCTREE_NODE);
				((COLOR_OCTREE_NODE*) ((char*) *pp + byte_offset))->key += c;
				((COLOR_OCTREE_NODE*) ((char*) *pp + byte_offset))->mask |= (unsigned char) (1 << bit);
			}
		}
	}
	i = d3_OctreeHeapSize;
	if (d3_OctreeHeapSize > 0) {
		do {
			d3_SiftDownOctreeHeap(i);
		} while (--i != 0);
	}
	return 1;
}
