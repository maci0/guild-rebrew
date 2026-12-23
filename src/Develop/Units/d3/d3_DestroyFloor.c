#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_material.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* Source pixels of eight textures in three sizes. */
#define FLOOR_TEXTURES(floor) ((void*(*) [8])(floor)->pad_30)

/* ADDRESS: GOLD 0x0043ff90 */
/* ADDRESS: GOLDDE 0x0043ff90 */
void d3_DestroyFloor(char* scene)
{
	D3_FLOOR_GOLD* floor;
	D3_FLOOR_CHUNK* chunk;
	int i;
	int j;

	floor = (D3_FLOOR_GOLD*) scene;
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 3; j++) {
			if (FLOOR_TEXTURES(floor)[j][i] != 0) {
				m_FreeTracked(FLOOR_TEXTURES(floor)[j][i]);
				FLOOR_TEXTURES(floor)[j][i] = 0;
			}
		}
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			chunk = &floor->chunks[i][j];
			m_FreeTracked(chunk->vertices);
			chunk->vertices = 0;
			m_FreeTracked(chunk->faces);
			chunk->faces = 0;
			m_FreeTracked(chunk->splits);
			chunk->splits = 0;
			m_FreeTracked(chunk->uvs);
			chunk->uvs = 0;
			if (chunk->has_water) {
				m_FreeTracked(chunk->water_rows);
				chunk->water_rows = 0;
				m_FreeTracked(chunk->water_vertices);
				chunk->water_vertices = 0;
				m_FreeTracked(chunk->water_faces);
				chunk->water_faces = 0;
			}
		}
	}
	if (floor->heightMap.up != 0) {
		m_FreeTracked(floor->heightMap.up);
		floor->heightMap.up = 0;
	}
	if (floor->textureMap != 0) {
		m_FreeTracked(floor->textureMap);
		floor->textureMap = 0;
	}
	if (floor->waterHeightMap.vp != 0) {
		m_FreeTracked(floor->waterHeightMap.vp);
		floor->waterHeightMap.vp = 0;
	}
	if (floor->lightMask.vp != 0) {
		m_FreeTracked(floor->lightMask.vp);
		floor->lightMask.vp = 0;
	}
	if (floor->lightOffsets.vp != 0) {
		m_FreeTracked(floor->lightOffsets.vp);
		floor->lightOffsets.vp = 0;
	}
	if (floor->waterRegions.vp != 0) {
		for (i = 0; i < floor->waterRegionCount; i++) {
			d3_ReleaseTexture(((D3_FLOOR_MATERIAL*) floor->waterRegions.vp)[i].base_texture);
		}
		m_FreeTracked(floor->waterRegions.vp);
		floor->waterRegions.vp = 0;
	}
	for (i = 0; i < 3; i++) {
		if (((void**) &floor->fullResolutionSubdivision)[i] != 0) {
			m_FreeTracked(((void**) &floor->fullResolutionSubdivision)[i]);
			((void**) &floor->fullResolutionSubdivision)[i] = 0;
		}
	}
	d3_ResetFloorTileCache();
	m_FreeTracked(floor);
}
