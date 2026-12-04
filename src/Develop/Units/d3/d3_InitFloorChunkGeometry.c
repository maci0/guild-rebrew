#include "Develop/Units/m_alloc/m_alloc.h"

/* Inferred: allocate and reset Gold's raw floor-chunk geometry at one LOD. */
#include "Develop/Units/d3/d3_floor_chunk_gold.h"
/* ADDRESS: GOLD 0x00441c50 */
void __cdecl d3_InitFloorChunkGeometry(D3_FLOOR_CHUNK_GOLD* chunk, unsigned int width, unsigned char lod)
{
    unsigned int side, count, i;
    char* point;
    char* polygon;
    side = width >> (lod & 31);
    chunk->f_5e = (char)255;
    chunk->f_58 = 0;
    chunk->f_61 = 0;
    chunk->f_20 = 0;
    chunk->f_10 = 0;
    if (chunk->f_18.vp == 0)
        chunk->f_18.vp = m_alloc((side + 2)*(side + 2)*0x50, (char*)0x5fbae0);
    if (chunk->f_28.vp == 0)
        chunk->f_28.vp = m_alloc((side + 1)*(side + 1)*0x50, (char*)0x5fbad0);
    if (chunk->f_30 == 0)
        chunk->f_30 = m_alloc((side + 2)*0x30, (char*)0x5fbab8);
    if (chunk->f_3c == 0) {
        chunk->f_44 = side*8 + 16;
        chunk->f_3c = m_alloc((chunk->f_44 +
            2*(side + 1)*(side + 1))*0x18, (char*)0x5fbaa4);
    }
    if (chunk->f_34 == 0) {
        chunk->f_60 = 0;
        chunk->f_1c = 0;
        chunk->f_2c = 0;
        chunk->f_24 = 0;
        chunk->f_14 = 0;
    }
    count = (side + 2)*(side + 2);
    for (i = 0; i < count; ++i) {
        point = chunk->f_18.p + i*0x50;
        *(int*)(point + 0x48) = 0;
        point[0x4c] = 0;
        *(int*)(point + 0x44) = 0xffffff;
        *(int*)(point + 0x40) = 0xffffff;
    }
    count = 2*(side + 1)*(side + 1);
    for (i = 0; i < count; ++i) {
        polygon = chunk->f_28.p + i*0x28;
        *(float*)(polygon + 0x18) = 16.0f;
        *(int*)(polygon + 0x20) = 0;
        *(int*)(polygon + 0x1c) = 0;
        polygon[0x24] = 0;
        *(int*)polygon = 0;
        *(int*)(polygon + 4) = 0;
        *(int*)(polygon + 8) = 0;
        *(int*)(polygon + 0x10) = 0;
        *(int*)(polygon + 0x14) = 0;
    }
}
