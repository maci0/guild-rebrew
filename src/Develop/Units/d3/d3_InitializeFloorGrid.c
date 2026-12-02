#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
void __cdecl d3_InitFloorChunkGeometry(char* chunk, unsigned int width, unsigned char lod);
void __cdecl d3_BuildFloorGeometry(int* floor);
void __cdecl d3_RebuildFloorLightMask(char* floor);

/* Inferred: allocate Gold's initial floor masks and clear/init its raw chunks. */
/* ADDRESS: GOLD 0x00441f50 */
void __cdecl d3_InitializeFloorGrid(char* floor)
{
    unsigned int n;
    char* chunk;
    int i, j;
    floor[0x1c6c] = (char)255;
    n = *(unsigned int*)floor;
    *(void**)(floor + 0x24) = m_alloc(n*n, (char*)0x5fbb64);
    n = *(unsigned int*)floor;
    *(void**)(floor + 0x28) = m_alloc((n*n) >> 2, (char*)0x5fbb54);
    n = *(unsigned int*)floor;
    *(void**)(floor + 0x2c) = m_alloc((n*n) >> 4, (char*)0x5fbb44);
    n = *(unsigned int*)floor;
    *(void**)(floor + 0x1c) = m_alloc(n*n, (char*)0x5fbb38);
    if (*(void**)(floor + 0x20) == 0) {
        n = *(unsigned int*)floor;
        *(void**)(floor + 0x20) = m_alloc(n*n*4, (char*)0x5fbb24);
    }
    chunk = floor + 0xe0;
    for (i = 0; i < 8; ++i) {
        for (j = 0; j < 8; ++j, chunk += 0x64) {
            memset(chunk, 0, 0x64);
            d3_InitFloorChunkGeometry(chunk, *(unsigned int*)(floor + 4),
                (unsigned char)(floor[0x1c71] & 15));
        }
    }
    d3_BuildFloorGeometry((int*)floor);
    d3_RebuildFloorLightMask(floor);
    floor[0x1c70] |= 1;
}
