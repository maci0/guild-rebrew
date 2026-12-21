#include "octree.h"

extern COLOR_OCTREE_NODE* d3_OctreeLevels[6];
extern OctRef* d3_OctreeHeap;
extern void* d3_OctreeAuxBuffer;
void free(void* p);

/* ADDRESS: GOLDDETL 0x00419ba0 */
/* ADDRESS: GOLDDE 0x00420900 */
void d3_FreeOctreeNodes(void)
{
	if (d3_OctreeLevels[0] != 0) {
		free(d3_OctreeLevels[0]);
	}
	if (d3_OctreeLevels[1] != 0) {
		free(d3_OctreeLevels[1]);
	}
	if (d3_OctreeLevels[2] != 0) {
		free(d3_OctreeLevels[2]);
	}
	if (d3_OctreeLevels[3] != 0) {
		free(d3_OctreeLevels[3]);
	}
	if (d3_OctreeLevels[4] != 0) {
		free(d3_OctreeLevels[4]);
	}
	if (d3_OctreeLevels[5] != 0) {
		free(d3_OctreeLevels[5]);
	}
	if (d3_OctreeHeap != 0) {
		free(d3_OctreeHeap);
	}
	if (d3_OctreeAuxBuffer != 0) {
		free(d3_OctreeAuxBuffer);
	}
}
