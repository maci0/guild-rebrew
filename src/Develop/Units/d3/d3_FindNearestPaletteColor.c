#include "Develop/Units/d3/d3_object.h"
extern unsigned int d3_OctreeHeapSize;
extern unsigned int* d3_OctreeSqDiffTable;

/* ADDRESS: GOLDDE 0x0041a6b0 */
int __cdecl d3_FindNearestPaletteColor(int r, int g, int b)
{
	unsigned int i;
	unsigned int d;
	unsigned int best;
	int bi;

	r = (r & 0xf8) + 4;
	g = (g & 0xf8) + 4;
	b = (b & 0xf8) + 4;
	best = 200000;
	for (i = 0; i < d3_OctreeHeapSize; i++) {
		d = d3_OctreeSqDiffTable[d3_OctreePalette[0][i] - r] + d3_OctreeSqDiffTable[d3_OctreePalette[2][i] - b];
		d += d3_OctreeSqDiffTable[d3_OctreePalette[1][i] - g];
		if (d < best) {
			best = d;
			bi = i;
		}
	}
	return bi;
}
