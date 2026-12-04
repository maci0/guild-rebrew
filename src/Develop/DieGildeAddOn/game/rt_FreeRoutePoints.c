

#include "Develop/DieGildeAddOn/game/spiel.h"
void m_FreeTracked(void*);

/* ADDRESS: GOLDDE 0x004abe00 */
void rt_FreeRoutePoints(char* p)
{
	char* q;

	while (p != 0) {
		q = p;
		p = *(char**) (p + 0x3c);
		m_FreeTracked(q);
	}
}
