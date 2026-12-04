#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDE 0x004abe00 */
void __cdecl rt_FreeRoutePoints(char* p)
{
	char* q;

	while (p != 0) {
		q = p;
		p = *(char**) (p + 0x3c);
		m_FreeTracked(q);
	}
}
