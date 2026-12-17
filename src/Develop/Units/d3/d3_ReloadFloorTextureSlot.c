#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"
extern char str_empty[];

int d3_LoadFloorTexture(char*, int, int);

/* ADDRESS: GOLDDETL 0x00438540 */
int d3_ReloadFloorTextureSlot(char* floor, int name, int idx)
{
	int r;

	((D3_FLOOR_TL*) floor)->textureNames[idx * 64] = (*str_empty);
	r = d3_LoadFloorTexture(floor, name, idx);
	if (r >= 0) {
		d3_InvalidateFloorChunks(floor);
	}
	return r;
}
