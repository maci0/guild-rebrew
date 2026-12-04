#include "Develop/Units/d3/d3_shadow_textures.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern unsigned int g_6b89ac;
extern unsigned int g_6b89a8;

#if defined(REBREW_GOLD)

/* ADDRESS: GOLD 0x0045ab80 */
void __cdecl d3s_FreeCache(void)
{
	void* p;

	p = *(void**) 0x633dd0;
	*(int*) 0x633dbc = 0;
	*(int*) 0x633db8 = 0;
	m_FreeTracked(p);
	*(int*) 0x633dd0 = 0;
}

#else

/* ADDRESS: GOLDTL 0x00456560 */
/* ADDRESS: GOLDDE 0x0044bd20 */
void __cdecl d3s_FreeCache(void)
{
	void* p;

	p = *(void**) &g_6b89b4;
	*(int*) &g_6b89ac = 0;
	*(int*) &g_6b89a8 = 0;
	m_FreeTracked(p);
	*(int*) &g_6b89b4 = 0;
}

#endif
