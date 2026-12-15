#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"
typedef struct {
	char pad0000[0x30];
	int anims[8];
} D3_FLOOR_TEXTURES;
/* SIZE 0x50 */

int d3_LoadFloorTexture(D3_FLOOR_TEXTURES*, char* name, int slot);

/* ADDRESS: GOLDTL 0x0043f9d0 */
void d3_ReloadFloorTextureSlots(D3_FLOOR_TEXTURES* o)
{
	int i;

	if (o == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) o);
	for (i = 0; i < 8; i++) {
		d3_LoadFloorTexture(o, ((D3_FLOOR_TL*) o)->textureNames + i * 0x40, i);
	}
}
