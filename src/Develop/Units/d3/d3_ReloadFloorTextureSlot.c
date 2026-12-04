#include "Develop/Units/d3/d3_object.h"
extern char str_empty[];

int __cdecl d3_LoadFloorTexture(char*, int, int);

/* ADDRESS: GOLDDE 0x00438540 */
int __cdecl d3_ReloadFloorTextureSlot(char* floor, int name, int idx)
{
	int r;

	floor[idx * 64 + 0x7e24] = (*str_empty);
	r = d3_LoadFloorTexture(floor, name, idx);
	if (r >= 0) {
		d3_InvalidateFloorChunks(floor);
	}
	return r;
}
