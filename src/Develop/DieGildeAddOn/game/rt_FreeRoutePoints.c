#include "Develop/DieGildeAddOn/game/route_point.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDETL 0x004abe00 */
void rt_FreeRoutePoints(char* head)
{
	ROUTING_NODE* point;

	while (head != 0) {
		point = (ROUTING_NODE*) head;
		head = (char*) point->next;
		m_FreeTracked(point);
	}
}
