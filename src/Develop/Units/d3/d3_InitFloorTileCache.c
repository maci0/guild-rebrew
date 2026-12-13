#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_object.h"

/* Inferred from the floor-cache allocation and weight-table setup. */
/* ADDRESS: GOLD 0x0043f180 */
void d3_InitFloorTileCache(unsigned int count)
{
	unsigned int i, offset;
	char* dst;

	unsigned int* ps;
	char** pp;
	unsigned char flag;
	*(unsigned int*) 0x633744 = count;
	*(void**) 0x63374c = m_alloc(count * 68, (const char*) 0x5fb974);
	ps = &count;
	pp = &dst;
	offset = 0;
	for (i = 0; i < *(unsigned int*) 0x633744;) {
		*(int*) (*(char**) 0x63374c + offset) = 0;
		(*(char**) 0x63374c)[offset + 0x40] = 0;
		*(int*) (*(char**) 0x63374c + offset + 4) = 0;
		*(int*) (*(char**) 0x63374c + offset + 8) = 0;
		*pp = *(char**) 0x63374c + offset + 0x24;
		*ps = 25;
		memset(dst, 0, count);
		++i;
		offset += 0x44;
	}
	d3_BuildFloorBlendWeights((unsigned char*) 0xfbcd40, 64);
	d3_BuildFloorBlendWeights((unsigned char*) 0xfbbd40, 32);
	d3_BuildFloorBlendWeights((unsigned char*) 0xfbb900, 16);
	flag = *(unsigned char*) 0x631220;
	*(void**) 0x5fb970 = (void*) d3_BlitWeightedFloorRows16;
	if (flag == 0) {
		*(void**) 0x5fb970 = (void*) 0x43eab0;
	}
}
