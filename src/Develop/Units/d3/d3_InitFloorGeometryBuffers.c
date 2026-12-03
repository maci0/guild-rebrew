#include "Develop/Units/d3/d3_floor_chunk_gold.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_floor_gold.h"
void __cdecl d3_InitFloorChunkGeometry(char* chunk, unsigned int width, unsigned char lod);
void __cdecl d3_BuildFloorGeometry(int* floor);

/* Inferred: lazily allocate Gold's masks and initialize all 64 floor chunks. */
/* ADDRESS: GOLD 0x00441ea0 */
void __cdecl d3_InitFloorGeometryBuffers(D3_FLOOR_GOLD* floor)
{
    int i, j, side;
    D3_FLOOR_CHUNK_GOLD* chunk;
    void** mip;
    if (floor->f_1c.vp == 0) {
        side = floor->f_0.s32;
        floor->f_1c.vp = m_alloc((unsigned int)side*side + 1, (char*)0x5fbb0c);
    }
    i = 0;
    mip = (void**)(((char *) floor) + 0x24);
    for (; i < 3; ++i, ++mip) {
        if (*mip == 0) {
            side = floor->f_0.s32 >> i;
            *mip = m_alloc((unsigned int)side*side + 1, (char*)0x5fbaf4);
        }
    }
    chunk = (D3_FLOOR_CHUNK_GOLD*) (((char *) floor) + 0xe0);
    for (i = 0; i < 8; ++i) {
        for (j = 0; j < 8; ++j)
            d3_InitFloorChunkGeometry((char*) &chunk[i * 8 + j], floor->f_4.u32,
                (floor->f_1c71 & 15));
    }
    d3_BuildFloorGeometry((int*)floor);
    floor->f_1c70.c |= 1;
}
