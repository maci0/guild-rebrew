#include "Develop/Units/m_alloc/m_alloc.h"

/* Inferred: allocate and reset Gold's raw floor-chunk geometry at one LOD. */
#include "Develop/Units/d3/d3_floor_chunk_gold.h"
/* ADDRESS: GOLD 0x00441c50 */
void d3_InitFloorChunkGeometry(D3_FLOOR_CHUNK_GOLD* chunk, unsigned int width, unsigned char lod)
{
	unsigned int side, count, i;
	char* point;
	char* polygon;
	int value;

	side = width >> (lod & 31);
	value = 0xffffff;
	chunk->f_5e = 255;
	chunk->f_58 = 0;
	chunk->f_61 = 0;
	chunk->f_20 = 0;
	chunk->f_10 = 0;
	if (chunk->f_18 == 0) {
		count = side + 2;
		count = count * count;
		count = count * 80;
		chunk->f_18 = m_alloc(count, (char*) 0x5fbae0);
	}
	if (chunk->f_28 == 0) {
		count = side + 1;
		count = count * count;
		count = count * 80;
		chunk->f_28 = m_alloc(count, (char*) 0x5fbad0);
	}
	if (chunk->f_30 == 0) {
		count = side * 3 + 6;
		count = count * 16;
		chunk->f_30 = m_alloc(count, (char*) 0x5fbab8);
	}
	if (chunk->f_3c == 0) {
		count = side + 1;
		chunk->f_44 = side * 8 + 16;
		count = count * count * 2;
		count = chunk->f_44 + count;
		count = count * 3;
		count = count * 8;
		chunk->f_3c = m_alloc(count, (char*) 0x5fbaa4);
	}
	if (chunk->f_34 == 0) {
		chunk->f_60 = 0;
		chunk->f_1c = 0;
		chunk->f_2c = 0;
		chunk->f_24 = 0;
		chunk->f_14 = 0;
	}
	count = (side + 2) * (side + 2);
	while (count > 0) {
		point = chunk->f_18;
		point = point + count * 0x50 - 0x50;
		*(int*) (point + 0x48) = 0;
		point = chunk->f_18;
		point = point + count * 0x50 - 0x50;
		point[0x4c] = 0;
		point = chunk->f_18;
		point = point + count * 0x50 - 0x50;
		*(int*) (point + 0x44) = value;
		point = chunk->f_18;
		point = point + count * 0x50 - 0x50;
		*(int*) (point + 0x40) = value;
		--count;
	}
	count = 2 * (side + 1) * (side + 1);
	while (count > 0) {
		polygon = chunk->f_28;
		polygon = polygon + count * 0x28 - 0x28;
		*(float*) (polygon + 0x18) = 16.0f;
		polygon = chunk->f_28;
		polygon = polygon + count * 0x28 - 0x28;
		*(int*) (polygon + 0x20) = 0;
		polygon = chunk->f_28;
		polygon = polygon + count * 0x28 - 0x28;
		*(int*) (polygon + 0x1c) = 0;
		polygon = chunk->f_28;
		polygon = polygon + count * 0x28 - 0x28;
		polygon[0x24] = 0;
		polygon = chunk->f_28;
		polygon = polygon + count * 0x28 - 0x28;
		*(int*) polygon = 0;
		polygon = chunk->f_28;
		polygon = polygon + count * 0x28 - 0x28;
		*(int*) (polygon + 4) = 0;
		polygon = chunk->f_28;
		polygon = polygon + count * 0x28 - 0x28;
		*(int*) (polygon + 8) = 0;
		polygon = chunk->f_28;
		polygon = polygon + count * 0x28 - 0x28;
		*(int*) (polygon + 0x10) = 0;
		polygon = chunk->f_28;
		polygon = polygon + count * 0x28 - 0x28;
		*(int*) (polygon + 0x14) = 0;
		--count;
	}
}
