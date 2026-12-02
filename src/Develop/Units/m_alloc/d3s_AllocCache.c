extern unsigned int g_6b89a8;
extern unsigned int g_6b89ac;
#include "Develop/Units/d3/d3_shadow_textures.h"


void* __cdecl m_alloc(int, void*);

/* ADDRESS: GOLDDE 0x0044bcf0 */
void __cdecl d3s_AllocCache(int count, int maxAge)
{
	*(int*) &g_6b89a8 = count;
	*(int*) &g_6b89ac = maxAge;
	*(void**) &g_6b89b4 = m_alloc(count * 20, "d3s:Cache");
}
