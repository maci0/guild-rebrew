#include "Develop/Units/m_alloc/m_alloc.h"

/* Inferred: allocate and reset Gold's raw floor-chunk geometry at one LOD. */
/* ADDRESS: GOLD 0x00441c50 */
void __cdecl d3_InitFloorChunkGeometry(char* chunk, unsigned int width, unsigned char lod)
{
    unsigned int side, count, i;
    char* point;
    char* polygon;
    side = width >> (lod & 31);
    chunk[0x5e] = (char)255;
    *(int*)(chunk + 0x58) = 0;
    chunk[0x61] = 0;
    *(int*)(chunk + 0x20) = 0;
    *(int*)(chunk + 0x10) = 0;
    if (*(void**)(chunk + 0x18) == 0)
        *(void**)(chunk + 0x18) = m_alloc((side + 2)*(side + 2)*0x50, (char*)0x5fbae0);
    if (*(void**)(chunk + 0x28) == 0)
        *(void**)(chunk + 0x28) = m_alloc((side + 1)*(side + 1)*0x50, (char*)0x5fbad0);
    if (*(void**)(chunk + 0x30) == 0)
        *(void**)(chunk + 0x30) = m_alloc((side + 2)*0x30, (char*)0x5fbab8);
    if (*(void**)(chunk + 0x3c) == 0) {
        *(unsigned int*)(chunk + 0x44) = side*8 + 16;
        *(void**)(chunk + 0x3c) = m_alloc((*(unsigned int*)(chunk + 0x44) +
            2*(side + 1)*(side + 1))*0x18, (char*)0x5fbaa4);
    }
    if (*(void**)(chunk + 0x34) == 0) {
        chunk[0x60] = 0;
        *(int*)(chunk + 0x1c) = 0;
        *(int*)(chunk + 0x2c) = 0;
        *(int*)(chunk + 0x24) = 0;
        *(int*)(chunk + 0x14) = 0;
    }
    count = (side + 2)*(side + 2);
    for (i = 0; i < count; ++i) {
        point = *(char**)(chunk + 0x18) + i*0x50;
        *(int*)(point + 0x48) = 0;
        point[0x4c] = 0;
        *(int*)(point + 0x44) = 0xffffff;
        *(int*)(point + 0x40) = 0xffffff;
    }
    count = 2*(side + 1)*(side + 1);
    for (i = 0; i < count; ++i) {
        polygon = *(char**)(chunk + 0x28) + i*0x28;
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
