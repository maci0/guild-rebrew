#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_object.h"
void d3_InitFloorChunkGeometry(char* chunk, unsigned int width, unsigned char lod);
void d3_RebuildFloorLightMask(char* floor);

/* Inferred: allocate Gold's initial floor masks and clear/init its raw chunks. */
/* ADDRESS: GOLD 0x00441f50 */
void d3_InitializeFloorGrid(D3_FLOOR_GOLD* floor)
{
	volatile char* chunk;
	volatile int j;
	volatile int i;
	volatile int count;
	volatile char* end;
	char* p;
	unsigned int n;
	char** ppchunk;
	int* pj;
	int* pi;
	int* pcount;
	char** pend;

	floor->f_1c6c.c = 255;
	n = floor->f_0.u32;
	floor->f_24.vp = m_alloc(n * n, (char*) 0x5fbb64);
	n = floor->f_0.u32;
	floor->f_28 = m_alloc((n * n) >> 2, (char*) 0x5fbb54);
	n = floor->f_0.u32;
	floor->f_2c = m_alloc((n * n) >> 4, (char*) 0x5fbb44);
	n = floor->f_0.u32;
	floor->f_1c.vp = m_alloc(n * n, (char*) 0x5fbb38);
	if (floor->f_20.vp == 0) {
		n = floor->f_0.u32;
		floor->f_20.vp = m_alloc(n * n * 4, (char*) 0x5fbb24);
	}
	ppchunk = &chunk;
	pj = &j;
	pi = &i;
	pcount = &count;
	pend = &end;
	*pcount = 0x64;
	p = ((char*) floor) + 0xe0;
	*pi = 8;
	do {
		*ppchunk = p;
		*pj = 8;
		do {
			*pend = p;
			memset(*pend, 0, *pcount);
			d3_InitFloorChunkGeometry(p, floor->f_4.u32, (floor->f_1c71 & 15));
			*ppchunk += 0x64;
			--*pj;
			p = *ppchunk;
		} while (*pj != 0);
		--*pi;
	} while (*pi != 0);
	d3_BuildFloorGeometry((int*) floor);
	d3_RebuildFloorLightMask((char*) floor);
	floor->f_1c70.c |= 1;
}
