#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
void d3_InitFloorChunkGeometry(char* chunk, unsigned int width, unsigned char lod);
void d3_RebuildFloorLightMask(char* floor);

/* Inferred: allocate Gold's initial floor masks and clear/init its raw chunks. */
/* ADDRESS: GOLD 0x00441f50 */
/* ADDRESS: GOLDDE 0x00441f50 */
void d3_InitializeFloorGrid(D3_FLOOR_GOLD* floor)
{
	unsigned int n;
	char* chunk[1];
	volatile int j;
	volatile int i;
	volatile int count;
	char* p[1];

	floor->waterTextureSlot.c = 255;
	n = floor->heightGridSide.u32;
	floor->fullResolutionSubdivision.vp = m_alloc(n * n, "d3_fl:Divide0");
	n = floor->heightGridSide.u32;
	floor->halfResolutionSubdivision = m_alloc((n * n) >> 2, "d3_fl:Divide1");
	n = floor->heightGridSide.u32;
	floor->quarterResolutionSubdivision = m_alloc((n * n) >> 4, "d3_fl:Divide2");
	n = floor->heightGridSide.u32;
	floor->lightMask.vp = m_alloc(n * n, "d3_fl:Light");
	if (floor->lightOffsets.vp == 0) {
		n = floor->heightGridSide.u32;
		floor->lightOffsets.vp = m_alloc(n * n * 4, "d3_fl:LightOffset");
	}
	count = 0x64;
	chunk[0] = ((char*) floor) + 0xe0;
	i = 8;
	do {
		j = 8;
		do {
			p[0] = chunk[0];
			memset(p[0], 0, count);
			d3_InitFloorChunkGeometry(p[0], floor->floorCellSpan.u32, floor->chunkRenderModeFlags & 15);
			chunk[0] += 0x64;
		} while (--j != 0);
	} while (--i != 0);
	d3_BuildFloorGeometry((int*) floor);
	d3_RebuildFloorLightMask((char*) floor);
	floor->renderFlags.c |= 1;
}
