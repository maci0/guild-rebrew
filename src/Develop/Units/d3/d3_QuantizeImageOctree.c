/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern int d3_OctreeTablesInitialized;
int d3_QuantizeImagePixels(void* dst, void* src, int w, int h, int pitch);

/* ADDRESS: GOLDDETL 0x00419970 */
int d3_QuantizeImageOctree(void* dst, void* src, int w, int h, int mode, int pitch, int fmt)
{
	if (d3_OctreeTablesInitialized == 0) {
		d3_OctreeTablesInitialized = 1;
		d3_InitOctreeTables();
	}
	if (!d3_AllocOctreeNodes()) {
		d3_FreeOctreeNodes();
		return 0;
	}
	if (!d3_BuildOctreeHistogram(dst, (w * h))) {
		d3_FreeOctreeNodes();
		return 0;
	}
	d3_ReduceOctreeColors(mode);
	d3_AssignOctreePalette(0, 0);
	if (!d3_QuantizeImagePixels(dst, src, w, h, pitch)) {
		d3_FreeOctreeNodes();
		return 0;
	}
	d3_FreeOctreeNodes();
	d3_CopyOctreePalette(fmt);
	return 1;
}
