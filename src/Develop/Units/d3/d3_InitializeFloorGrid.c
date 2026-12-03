#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_floor_gold.h"
void __cdecl d3_InitFloorChunkGeometry(char* chunk, unsigned int width, unsigned char lod);
void __cdecl d3_BuildFloorGeometry(int* floor);
void __cdecl d3_RebuildFloorLightMask(char* floor);

/* Inferred: allocate Gold's initial floor masks and clear/init its raw chunks. */
/* ADDRESS: GOLD 0x00441f50 */
void __cdecl d3_InitializeFloorGrid(D3_FLOOR_GOLD* floor)
{
    unsigned int n;
    char* chunk;
    int i, j;
    floor->f_1c6c.c = 255;
    n = floor->f_0.u32;
    floor->f_24.vp = m_alloc(n*n, (char*)0x5fbb64);
    n = floor->f_0.u32;
    floor->f_28 = m_alloc((n*n) >> 2, (char*)0x5fbb54);
    n = floor->f_0.u32;
    floor->f_2c = m_alloc((n*n) >> 4, (char*)0x5fbb44);
    n = floor->f_0.u32;
    floor->f_1c.vp = m_alloc(n*n, (char*)0x5fbb38);
    if (floor->f_20.vp == 0) {
        n = floor->f_0.u32;
        floor->f_20.vp = m_alloc(n*n*4, (char*)0x5fbb24);
    }
    chunk = ((char *) floor) + 0xe0;
    for (i = 0; i < 8; ++i) {
        for (j = 0; j < 8; ++j, chunk += 0x64) {
            memset(chunk, 0, 0x64);
            d3_InitFloorChunkGeometry(chunk, floor->f_4.u32,
                (floor->f_1c71 & 15));
        }
    }
    d3_BuildFloorGeometry((int*)floor);
    d3_RebuildFloorLightMask((char *) floor);
    floor->f_1c70.c |= 1;
}
