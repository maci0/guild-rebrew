#include "Develop/Units/d3/d3_shadow_textures.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern unsigned int d3s_ShadowCacheSlotSize;
extern unsigned int d3s_ShadowCacheCapacity;

#if defined(REBREW_GOLD)

/* ADDRESS: GOLD 0x0045ab80 */
/* ADDRESS: GOLDDE 0x0045ab90 */
void d3s_FreeCache(void)
{
	void* p;

	p = *(void**) &d3s_ShadowCacheEntries;
	*(int*) &d3s_ShadowCacheSlotSize = 0;
	*(int*) &d3s_ShadowCacheCapacity = 0;
	m_FreeTracked(p);
	*(int*) &d3s_ShadowCacheEntries = 0;
}

#else

/* ADDRESS: GOLDTL 0x00456560 */
/* ADDRESS: GOLDDETL 0x0044bd20 */
void d3s_FreeCache(void)
{
	void* p;

	p = *(void**) &d3s_ShadowCacheEntries;
	*(int*) &d3s_ShadowCacheSlotSize = 0;
	*(int*) &d3s_ShadowCacheCapacity = 0;
	m_FreeTracked(p);
	*(int*) &d3s_ShadowCacheEntries = 0;
}

#endif
