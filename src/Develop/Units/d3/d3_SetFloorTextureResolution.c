/* clang-format off */
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_object.h"
extern unsigned char d3_FloorTextureMipLevel;
extern unsigned char d3_FloorTileShift;
/* clang-format on */
/* ADDRESS: GOLD 0x0043f8a0 */
/* ADDRESS: GOLDDE 0x0043f8a0 */
void d3_SetFloorTextureResolution(unsigned int n)
{
	unsigned int v, shift;
	unsigned char level;
	if (n > 256 || n < 4) {
		return;
	}
	v = n > 64 ? 64 : n;
	shift = 0;
	while (!(v & 1)) {
		v >>= 1;
		++shift;
	}
	d3_FloorTextureMipLevel = 2;
	*(unsigned int*) &d3_FloorTileTexResolution = 1 << shift;
	d3_FloorTileShift = 6 - shift;
	level = (n >> 7);
	if (level <= 2) {
		d3_FloorTextureMipLevel = level;
	}
	d3_BuildFloorTileAtlasCoordinates((float*) d3_FloorTileUvs);
	d3_ResetFloorTileCache();
}
