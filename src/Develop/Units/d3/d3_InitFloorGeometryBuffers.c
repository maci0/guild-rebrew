#include "Develop/Units/m_alloc/m_alloc.h"
void __cdecl d3_InitFloorChunkGeometry(char* chunk, unsigned int width, unsigned char lod);
void __cdecl d3_BuildFloorGeometry(int* floor);

/* Inferred: lazily allocate Gold's masks and initialize all 64 floor chunks. */
/* ADDRESS: GOLD 0x00441ea0 */
void __cdecl d3_InitFloorGeometryBuffers(char* floor)
{
    int i, j, side;
    char* chunk;
    void** mip;
    if (*(void**)(floor + 0x1c) == 0) {
        side = *(int*)floor;
        *(void**)(floor + 0x1c) = m_alloc((unsigned int)side*side + 1, (char*)0x5fbb0c);
    }
    mip = (void**)(floor + 0x24);
    for (i = 0; i < 3; ++i, ++mip) {
        if (*mip == 0) {
            side = *(int*)floor >> i;
            *mip = m_alloc((unsigned int)side*side + 1, (char*)0x5fbaf4);
        }
    }
    chunk = floor + 0xe0;
    for (i = 0; i < 8; ++i) {
        for (j = 0; j < 8; ++j, chunk += 0x64)
            d3_InitFloorChunkGeometry(chunk, *(unsigned int*)(floor + 4),
                (unsigned char)(floor[0x1c71] & 15));
    }
    d3_BuildFloorGeometry((int*)floor);
    floor[0x1c70] |= 1;
}
