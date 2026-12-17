#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

/* ADDRESS: GOLDDETL 0x0044f3a0 */
int d3sm_GetCellMaterial(int x, int y, int* img)
{
	int off;
	int k;
	int i;

	off = (img[0] - 1 & y) * img[0] + (img[0] - 1 & x);
	if ((((unsigned char*) img[5])[off] & 0x80) != 0) {
		return 0;
	}
	if (d3_CachedTerrainMap != img) {
		for (k = 0; k < 8; k++) {
			d3_TerrainLayerSurfaceTypes[k] = 1;
			if (((D3_FLOOR_TL*) img)->textureNames[k * 0x40] != 0) {
				for (i = 0; i < 15; i++) {
					if (strstr(_strupr(((D3_FLOOR_TL*) img)->textureNames + k * 0x40), d3_TerrainSurfaceNames[i]) !=
						0) {
						d3_TerrainLayerSurfaceTypes[k] = i;
						break;
					}
				}
			}
		}
		d3_CachedTerrainMap = img;
	}
	return d3_TerrainLayerSurfaceTypes[((unsigned char*) img[5])[off]];
}
