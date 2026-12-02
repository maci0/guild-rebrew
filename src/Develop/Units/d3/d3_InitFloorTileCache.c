#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
void __cdecl d3_BuildFloorBlendWeights(unsigned char*, unsigned int);
void __cdecl d3_BlitWeightedFloorRows16(char*, unsigned char*, unsigned char**, unsigned int);

/* Inferred from the floor-cache allocation and weight-table setup. */
/* ADDRESS: GOLD 0x0043f180 */
void __cdecl d3_InitFloorTileCache(unsigned int count)
{
    unsigned int i, offset;
    *(unsigned int*)0x633744 = count;
    *(void**)0x63374c = m_alloc(count * 68, (const char*)0x5fb974);
    offset = 0;
    for (i = 0; i < *(unsigned int*)0x633744; ++i) {
        *(int*)(*(char**)0x63374c + offset) = 0;
        (*(char**)0x63374c)[offset + 0x40] = 0;
        *(int*)(*(char**)0x63374c + offset + 4) = 0;
        *(int*)(*(char**)0x63374c + offset + 8) = 0;
        memset(*(char**)0x63374c + offset + 0x24, 0, 25);
        offset += 0x44;
    }
    d3_BuildFloorBlendWeights((unsigned char*)0xfbcd40, 64);
    d3_BuildFloorBlendWeights((unsigned char*)0xfbbd40, 32);
    d3_BuildFloorBlendWeights((unsigned char*)0xfbb900, 16);
    *(void**)0x5fb970 = (void*)d3_BlitWeightedFloorRows16;
    if (*(unsigned char*)0x631220 == 0)
        *(void**)0x5fb970 = (void*)0x43eab0;
}
