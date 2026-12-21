#include "Develop/Units/m_alloc/m_alloc.h"

/* Inferred: allocate and reset Gold's raw floor-chunk geometry at one LOD. */
#include "Develop/Units/d3/d3_floor_chunk_gold.h"
/* ADDRESS: GOLD 0x00441c50 */
/* ADDRESS: GOLDDE 0x00441c50 */
void d3_InitFloorChunkGeometry(D3_FLOOR_CHUNK_GOLD* chunk, unsigned int width, unsigned char lod)
{
	unsigned int side, count, byte_offset;
	char* point;
	char* polygon;
	int point_default;

	point_default = 0xffffff;
	side = width >> lod;
	count = (unsigned int) chunk->pointBuffer;
	chunk->currentLodStep = 255;
	chunk->lodChangeFrames = 0;
	chunk->pendingLodStep = 0;
	chunk->f_20 = 0;
	chunk->f_10 = 0;
	if (count != 0) {
		goto L_47;
	}
	count = side + 2;
	count = count * count;
	count = count * 5;
	count = count << 4;
	chunk->pointBuffer = m_alloc(count, "d3_fl:TilePoints");
L_47:
	if (chunk->polygonBuffer != 0) {
		goto L_69;
	}
	count = side + 1;
	count = count * count;
	count = count * 5;
	count = count << 4;
	chunk->polygonBuffer = m_alloc(count, "d3_fl:TilePolys");
L_69:
	if (chunk->splitUpdateBuffer != 0) {
		goto L_86;
	}
	count = side * 3 + 6;
	count = count << 4;
	chunk->splitUpdateBuffer = m_alloc(count, "d3_fl:TileSplitUpdate");
L_86:
	if (chunk->bpBuffer != 0) {
		goto L_b7;
	}
	chunk->f_44 = side * 8 + 16;
	count = side + 1;
	count = count * count;
	count = count * 2;
	count = chunk->f_44 + count;
	count = count * 3;
	count = count << 3;
	chunk->bpBuffer = m_alloc(count, "d3_fl:TileBPBuffer");
L_b7:
	if (chunk->f_34 != 0) {
		goto L_cb;
	}
	chunk->f_60 = 0;
	chunk->f_1c = 0;
	chunk->f_2c = 0;
	chunk->f_24 = 0;
	chunk->f_14 = 0;
L_cb:
	count = (side + 2) * (side + 2);
	if (count <= 0) {
		goto L_100;
	}
	byte_offset = 0;
	while (1) {
		point = chunk->pointBuffer;
		byte_offset = byte_offset + 0x50;
		count = count - 1;
		*(int*) (byte_offset + point - 8) = 0;
		point = chunk->pointBuffer;
		*(char*) (byte_offset + point - 4) = 0;
		point = chunk->pointBuffer;
		*(int*) (byte_offset + point - 0xc) = point_default;
		point = chunk->pointBuffer;
		*(int*) (byte_offset + point - 0x10) = point_default;
		if (count != 0) {
			goto L_dd;
		}
		break;
	L_dd:;
	}
L_100:
	count = (side + 1) * (side + 1);
	count = count + count;
	if (count == 0) {
		goto L_156;
	}
	byte_offset = 0;
	while (1) {
		polygon = chunk->polygonBuffer;
		*(float*) (polygon + byte_offset + 0x18) = 16.0f;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset + 0x20) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset + 0x1c) = 0;
		polygon = chunk->polygonBuffer;
		*(char*) (polygon + byte_offset + 0x24) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (byte_offset + polygon) = 0;
		polygon = chunk->polygonBuffer;
		byte_offset += 0x28;
		count--;
		*(int*) (polygon + byte_offset - 0x24) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset - 0x20) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset - 0x18) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset - 0x14) = 0;
		if (count != 0) {
			goto L_111;
		}
		break;
	L_111:;
	}
L_156:;
}
