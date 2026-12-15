#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"
int d3_LoadFloorTexture(D3_FLOOR_TL*, char* name, int slot);

/* ADDRESS: GOLDTL 0x0043f9d0 */
void d3_ReloadFloorTextureSlots(D3_FLOOR_TL* o)
{
	int i;

	if (o == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) o);
	for (i = 0; i < 8; i++) {
		d3_LoadFloorTexture(o, o->textureNames + i * 0x40, i);
	}
}
