#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char* g_6b7fd4;
extern char* g_6b7fd8;

/* ADDRESS: GOLD 0x0042ebc0 */
/* ADDRESS: GOLDTL 0x0042e0e0 */
/* ADDRESS: GOLDDE 0x00427eb0 */
void __cdecl tr_FreeStartupBuffer(void)
{
	if (g_6b7fd8 != 0 && g_6b7fd8 >= g_6b7fd0) {
		m_FreeTracked(g_6b7fd8);
		g_6b7fd0 = 0;
		g_6b7fd4 = 0;
		g_6b7fd8 = 0;
		return;
	}
	__asm { int 3 }
}
