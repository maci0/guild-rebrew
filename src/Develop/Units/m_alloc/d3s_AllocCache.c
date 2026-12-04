extern unsigned int d3s_ShadowCacheCapacity;
extern unsigned int d3s_ShadowCacheSlotSize;
#include "Develop/Units/d3/d3_shadow_textures.h"


void* __cdecl m_alloc(int, void*);

/* ADDRESS: GOLDDE 0x0044bcf0 */
void __cdecl d3s_AllocCache(int count, int maxAge)
{
	*(int*) &d3s_ShadowCacheCapacity = count;
	*(int*) &d3s_ShadowCacheSlotSize = maxAge;
	*(void**) &d3s_ShadowCacheEntries = m_alloc(count * 20, "d3s:Cache");
}
