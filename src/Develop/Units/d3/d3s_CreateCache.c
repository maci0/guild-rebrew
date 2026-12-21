#include "Develop/Units/d3/d3_shadow_textures.h"
extern unsigned int d3s_ShadowCacheCapacity;
extern unsigned int d3s_ShadowCacheSlotSize;
extern char str_d3s_Cache[];

#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLD 0x0045ab50 */
/* ADDRESS: GOLDDE 0x0045ab60 */
void d3s_CreateCache(int a, int b)
{
	*(int*) &d3s_ShadowCacheCapacity = a;
	*(int*) &d3s_ShadowCacheSlotSize = b;
	*(void**) &d3s_ShadowCacheEntries = m_alloc(a * 20, str_d3s_Cache);
}
