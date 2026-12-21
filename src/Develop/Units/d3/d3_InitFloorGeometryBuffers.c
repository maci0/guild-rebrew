#include "Develop/Units/d3/d3_floor_chunk_gold.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void d3_InitFloorChunkGeometry(char* chunk, unsigned int width, unsigned char lod);

/* Inferred: lazily allocate Gold's masks and initialize all 64 floor chunks. */
/* ADDRESS: GOLD 0x00441ea0 */
/* ADDRESS: GOLDDE 0x00441ea0 */
void d3_InitFloorGeometryBuffers(D3_FLOOR_GOLD* floor)
{
	int i, j, side;
	D3_FLOOR_CHUNK_GOLD* chunk;
	void** mip;
	if (floor->lightMask.vp == 0) {
		side = floor->heightGridSide.s32;
		floor->lightMask.vp = m_alloc((unsigned int) side * side + 1, "d3fl:Inflate(f->light)");
	}
	i = 0;
	mip = (void**) (((char*) floor) + 0x24);
	for (; i < 3; ++i, ++mip) {
		if (*mip == 0) {
			side = floor->heightGridSide.s32 >> i;
			*mip = m_alloc((unsigned int) side * side + 1, "d3fl:Inflate(f->divide)");
		}
	}
	chunk = (D3_FLOOR_CHUNK_GOLD*) (((char*) floor) + 0xe0);
	for (i = 0; i < 8; ++i) {
		for (j = 0; j < 8; ++j) {
			d3_InitFloorChunkGeometry(
				(char*) &chunk[i * 8 + j],
				floor->floorCellSpan.u32,
				(floor->chunkRenderModeFlags & 15)
			);
		}
	}
	d3_BuildFloorGeometry((int*) floor);
	floor->renderFlags.c |= 1;
}
